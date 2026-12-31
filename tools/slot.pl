#!/usr/bin/perl
# Stands in for clang++ and ld.lld in toolchains/*/bin (installed by tools/limit.sh). Every compile of this project and of all workers
# waits here for one of a few slots (config/slots). While config/low_priority exists it also runs in macOS background mode.
# When all slots of this Mac are taken, a clang 7.0.0 compile or link may run on a compile VM instead (config/remote: "host jobs [login]" per line; no file: never).
# Only our own source, after the preprocessor, and its profile counts are sent. A VM that fails is left alone for a minute and the job runs here.
use Fcntl ':flock'; use Cwd 'abs_path'; use File::Basename; use File::Temp 'tempfile'; use IPC::Open2; use strict;
$^F = 1000;                                       # keep the lock open across exec: it is freed when the compiler ends
my $bin = dirname(abs_path(dirname($0)) . '/x'); my $name = basename($0, '.new');
my $root = abs_path("$bin/../../.."); our $keep; my $no_vm; my %file;
my $real = $name eq 'ld.lld' ? 'lld' : 'clang';
if (-e "$root/config/low_priority") { setpriority(0, 0, 15); setpriority(4, 0, 0x1000); } # low priority; background mode: efficiency cores
unless ($ENV{LASD_SLOT}) {
    my $n = 2; if (open(my $c, '<', "$root/config/slots")) { $n = int(<$c> // 2); }      # 0: nothing is compiled on this Mac
    mkdir "$root/build/slots"; my ($got, @vm); my $job = job();
    if ($job and open(my $c, '<', "$root/config/remote")) { while (<$c>) { push @vm, [$1, $2, $3 // 'root'] if /^\s*([\w.-]+)\s+(\d+)(?:\s+([\w-]+))?/ } }
    if (my $only = $ENV{LASD_REMOTE}) { $job or die "slot: not a job for a VM\n"; $n = 0; @vm = grep { $_->[0] eq $only } @vm }      # for tests: this VM or nothing
    die "slot: this Mac compiles nothing now (config/slots is 0) and this job cannot go to a VM: run it on the Mac mini, tools/mini.sh run\n" if !$n and (!$job or !@vm);
    until ($got) {
        for my $i (1 .. $n) { $got = take($i); last if $got }
        last if $got;
        for my $v (@vm) {
            my ($h, $k, $u) = @$v; my $down = "$root/build/slots/$h.down"; next if -e $down and time - (stat _)[9] < 60;
            last if $no_vm;                       # the source does not get through the preprocessor: it runs here and says why
            for my $i (1 .. $k) { my $l = take("$h.$i") or next; my $r = remote($h, $i, $job, $u); exit $r if defined $r; flock($l, LOCK_UN); last if $no_vm; open(my $f, '>', $down); print $f "$$\n"; close $f; last }
        }
        if (!$n and $no_vm) { $got = take('errors'); last if $got }     # only to say what is wrong with the source
        select(undef, undef, undef, 0.1 + rand 0.1);
    }
    $ENV{LASD_SLOT} = 1; $keep = $got; %file = ();
}
exec { "$bin/$real" } "$bin/$name", @ARGV; die "slot: $!";

sub slurp { open(my $f, '<', $_[0]) or return ''; binmode $f; local $/; return <$f> // '' }

# Each lock file is opened once and only its lock is tried again (about a fifth less work while waiting).
sub take { my $f = $file{$_[0]}; if (!$f) { open($f, '>>', "$root/build/slots/$_[0]") or die "slot: $!"; $file{$_[0]} = $f } return flock($f, LOCK_EX | LOCK_NB) ? $f : undef }

# The command split into what the preprocessor needs and what the compiler needs; nothing when it is not a plain compile of one source.
sub job {
    return if $bin !~ m{/7\.0\.0/bin$}; return link_job() if $name eq 'ld.lld'; my (@pre, @cc, $src, $out, $prof, $kind); my @a = @ARGV;
    while (defined(my $x = shift @a)) {
        if ($x =~ /^-(include|isystem|I|D|U)$/) { push @pre, $x, shift @a }
        elsif ($x =~ /^-[IDU]/) { push @pre, $x }
        elsif ($x eq '-o') { $out = shift @a }
        elsif ($x eq '-c' or $x eq '-S') { $kind = $x; push @cc, $x }
        elsif ($x =~ /^(-fprofile-instr-use=)(.+)/) { return if $prof; $prof = $2; push @cc, $1 . 'counts.profdata' }
        elsif ($x =~ /^-(Xclang|mllvm|target)$/) { push @cc, $x, shift @a }
        elsif ($x !~ /^-/) { return if $src or $x !~ /\.cpp$/; $src = $x }
        elsif ($x =~ /^-(E|M|save-temps|v$|#)/ or $x =~ m{/}) { return }
        else { push @cc, $x; push @pre, $x unless $x =~ /^-(fprofile|emit-llvm)/ }
    }
    return unless $src and $out and $kind and basename($src) =~ /^[\w.+-]+$/; return { pre => \@pre, cc => \@cc, src => $src, out => $out, prof => $prof };
}

# The link of a source built as the game was: bitcode files in, one object (<output>.lto.o) back.
sub link_job {
    my (@ld, @in, $out); my @a = @ARGV;
    while (defined(my $x = shift @a)) {
        if ($x eq '-o') { $out = shift @a }
        elsif ($x =~ /^-(mllvm|m)$/) { push @ld, $x, shift @a }
        elsif ($x =~ /^-/) { return if $x =~ m{/}; push @ld, $x }
        else { return if $x !~ /\.bc$/ or basename($x) !~ /^[\w.+-]+$/; push @in, $x }
    }
    return unless $out and @in and grep $_ eq '-save-temps', @ld; return { ld => \@ld, in => \@in, out => "$out.lto.o" };
}

# Runs the job on a VM: the exit status, or nothing when the VM or the preprocessor failed (the job then runs here and reports its own errors).
sub remote {
    my ($h, $i, $j, $u) = @_;
    my ($o, @files, @args) = ('out.o');
    if ($j->{ld}) {
        for (@{$j->{in}}) { my $d = slurp($_); return unless length $d; push @files, [basename($_), $d] }
        @args = (@{$j->{ld}}, '-o', 'out.elf', map basename($_), @{$j->{in}}); $o = 'out.elf.lto.o';
    } else {
        my $text; my $b = basename($j->{src}); $o = '-' if $j->{out} eq '-'; my $pid = open(my $p, '-|') // return;
        if (!$pid) { open(STDERR, '>', '/dev/null'); exec { "$bin/$real" } "$bin/$name", @{$j->{pre}}, '-E', $j->{src}; exit 127 }
        { local $/; $text = <$p>; } close $p; if ($?) { $no_vm = 1; return }
        push @files, [$b, $text]; if ($j->{prof}) { my $d = slurp($j->{prof}); return unless length $d; push @files, ['counts.profdata', $d] }
        @args = (@{$j->{cc}}, '-x', 'c++-cpp-output', $b, '-o', $o);
    }
    my $m = int(($i - 1) / 8); local $SIG{PIPE} = 'IGNORE';
    my $ssh = eval { open2(my $r, my $w, 'ssh', '-i', "$ENV{HOME}/.ssh/id_ed25519", qw(-o IdentitiesOnly=yes -o BatchMode=yes -o ConnectTimeout=3 -o ServerAliveInterval=5 -o ServerAliveCountMax=3
        -o ControlMaster=auto -o ControlPersist=600 -o LogLevel=ERROR), '-o', "ControlPath=/tmp/lasd-%C-$m", "$u\@$h", '/opt/las/cc');
        [$_[0], $r, $w] } or return;
    my (undef, $r, $w) = @$ssh; binmode $_ for $r, $w;
    print $w "tool $name\n", map("arg $_\n", @args), "out $o\n"; print $w "file $$_[0] ", length $$_[1], "\n", $$_[1] for @files;
    print $w "go\n"; close $w; my $l = <$r>; return unless defined $l and $l =~ /^done (\d+) (\d+) (\d+)$/; my ($rc, $ne, $no) = ($1, $2, $3); return if $rc > 1;
    my ($e, $d) = ('', ''); (read($r, $e, $ne) // -1) == $ne or return; (read($r, $d, $no) // -1) == $no or return; close $r;
    print STDERR $e; if ($rc == 0 or $j->{ld} and $no) { if ($o eq '-') { binmode STDOUT; print $d } else { open(my $f, '>', "$j->{out}.$$") or return; binmode $f; print $f $d; close $f or return; rename "$j->{out}.$$", $j->{out} or return } }
    return $rc;
}
