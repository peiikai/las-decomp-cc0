"""Rebuild docs/TOOLS.md from the description at the top of each tool.  ./run tooldoc"""
import ast, nso
o = ['# Commands', '', 'Run everything from the project folder as `./run <command>`. `./run tooldoc` rebuilds this file from the description at the',
     'top of each tool.', '']
for p in sorted((nso.ROOT / 'tools').glob('*.py')):
    d = ast.get_docstring(ast.parse(p.read_text()))
    o += [f'## {p.stem}', '', '```', d or '(no description)', '```', '']
(nso.ROOT / 'docs/TOOLS.md').write_text('\n'.join(o))
