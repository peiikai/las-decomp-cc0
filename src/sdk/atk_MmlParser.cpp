// nn::atk::detail::driver::MmlParser: reads the commands of a compiled sequence and applies them to a track. The names are guesses, after older sound
// libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
bool MmlParser::isPrintVariableEnabled = false;
namespace {
template <class T> inline T Clamp(T value, T low, T high) { if (value > high) return high; if (value < low) return low; return value; }
}
// 0x10f94e0 _ZNK2nn3atk6detail6driver9MmlParser5ParseEPNS2_16MmlSequenceTrackEb
SequenceTrack::ParseResult MmlParser::Parse(MmlSequenceTrack* track, bool isNoteOnEnabled) const {
    SequenceTrack::ParserTrackParam& param = track->GetParameter(); SequenceSoundPlayer* const player = track->GetPlayer(); const u8** const pointer = &param.currentAddress;
    ArgumentType argumentType = ArgumentType_None; ArgumentType argumentType2 = ArgumentType_None; bool isArgumentTypeUsed = false; bool isExecuted = true;
    u32 command = ReadByte(pointer);
    if (command == Command_If) { command = ReadByte(pointer); isExecuted = param.isCompared; }
    switch (command) {
    case Command_Time: command = ReadByte(pointer); argumentType2 = ArgumentType_S16; break;
    case Command_TimeRandom: command = ReadByte(pointer); argumentType2 = ArgumentType_Random; break;
    case Command_TimeVariable: command = ReadByte(pointer); argumentType2 = ArgumentType_Register; break;
    }
    if (command == Command_Random) { command = ReadByte(pointer); argumentType = ArgumentType_Random; isArgumentTypeUsed = true; }
    else if (command == Command_Variable) { command = ReadByte(pointer); argumentType = ArgumentType_Register; isArgumentTypeUsed = true; }
    if ((command & 0x80) == 0) {
        const u8 velocity = ReadByte(pointer); const int length = ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_Variable); int key = command + param.transpose;
        if (!isExecuted) return SequenceTrack::ParseResult_Continue;
        key = Clamp(key, 0, 127); if (!param.isMuted && isNoteOnEnabled) { NoteOnCommandProc(track, key, velocity, length > 0 ? length : -1, param.isTie); }
        if (param.isNoteWait) { param.wait = length; if (length == 0) { param.isNoteFinishWait = true; } }
        return SequenceTrack::ParseResult_Continue;
    }
    switch (command & 0xf0) {
    case 0x80:
        switch (command) {
        case Command_Wait: { const int argument = ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_Variable); if (isExecuted) { param.wait = argument; } break; }
        case Command_Program: { const int argument = ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_Variable); if (isExecuted) { CommandProc(track, command, argument, 0); } break; }
        case Command_OpenTrack: { const u8 trackNo = ReadByte(pointer); const u32 offset = Read24(pointer); if (isExecuted) { CommandProc(track, command, trackNo, offset); } break; }
        case Command_Jump: { const u32 offset = Read24(pointer); if (isExecuted) { CommandProc(track, command, offset, 0); } break; }
        case Command_Call: { const u32 offset = Read24(pointer); if (isExecuted) { CommandProc(track, command, offset, 0); } break; }
        }
        break;
    case 0xb0: case 0xc0: case 0xd0: {
        const u8 argument = ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_U8); int argument2 = 0; if (argumentType2 != ArgumentType_None) { argument2 = ReadArgument(pointer, player, track, argumentType2); }
        if (isExecuted) { int value; switch (command) { case Command_Transpose: case Command_PitchBend: value = static_cast<s8>(argument); break; default: value = argument; break; } CommandProc(track, command, value, argument2); }
        break;
    }
    case 0x90: if (isExecuted) { CommandProc(track, command, 0, 0); } break;
    case 0xe0: { const s16 argument = ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_S16); if (isExecuted) { CommandProc(track, command, argument, 0); } break; }
    case 0xf0:
        switch (command) {
        case Command_AllocateTrack: Read16(pointer); break;
        case Command_Finish: if (isExecuted) return SequenceTrack::ParseResult_Finish; break;
        case Command_Extended: {
            const u32 extended = ReadByte(pointer);
            int argument1; int argument2 = 0;
            switch (extended & 0xf0) {
            case 0xe0: argument1 = static_cast<u16>(ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_S16)); if (isExecuted) { CommandProc(track, (command << 8) + extended, argument1, argument2); } break;
            case 0x80: case 0x90: argument1 = ReadByte(pointer); argument2 = static_cast<s16>(ReadArgument(pointer, player, track, isArgumentTypeUsed ? argumentType : ArgumentType_S16)); if (isExecuted) { CommandProc(track, (command << 8) + extended, argument1, argument2); } break;
            case 0xa0: case 0xb0: argument1 = ReadByte(pointer); if (isExecuted) { CommandProc(track, (command << 8) + extended, argument1, argument2); } break;
            }
            break;
        }
        default: if (isExecuted) { CommandProc(track, command, 0, 0); } break;
        }
        break;
    }
    return SequenceTrack::ParseResult_Continue;
}
// 0x10f9990 _ZNK2nn3atk6detail6driver9MmlParser12ReadArgumentEPPKhPNS2_19SequenceSoundPlayerEPNS2_13SequenceTrackENS3_12ArgumentTypeE
int MmlParser::ReadArgument(const u8** pointer, SequenceSoundPlayer* player, SequenceTrack* track, ArgumentType type) const {
    switch (type) {
    case ArgumentType_U8: return ReadByte(pointer);
    case ArgumentType_S16: return Read16(pointer);
    case ArgumentType_Variable: { u32 value = 0; u8 byte; do { byte = ReadByte(pointer); value = value << 7 | (byte & 0x7f); } while (byte & 0x80); return value; }
    case ArgumentType_Random: { const s16 low = Read16(pointer); const s16 high = Read16(pointer); int random = GetRandom(); random *= (high - low) + 1; random >>= 16; return random + low; }
    case ArgumentType_Register: {
        const u8 number = ReadByte(pointer); const volatile s16* variable = nullptr;
        if (number < 0x20) { variable = player->GetVariable(number); } else if (number < 0x30) { variable = track->GetVariable(number - 0x20); }
        return variable != nullptr ? *variable : 0;
    }
    default: return 0;
    }
}
// 0x10f9b20 _ZNK2nn3atk6detail6driver9MmlParser11CommandProcEPNS2_16MmlSequenceTrackEjii
void MmlParser::CommandProc(MmlSequenceTrack* track, u32 command, int argument1, int argument2) const {
    SequenceTrack::ParserTrackParam& param = track->GetParameter(); SequenceSoundPlayer* const player = track->GetPlayer();
    if (command <= 0xff) {
        switch (command) {
        case Command_Program: if (argument1 < 0x10000) { param.programNo = static_cast<u16>(argument1); } break;
        case Command_OpenTrack: { SequenceTrack* const other = player->GetPlayerTrack(argument1); if (other == nullptr) break; if (other == track) break; other->Close(); other->SetSequenceData(param.baseAddress, argument2); other->Open(); break; }
        case Command_Call: if (param.callStackDepth >= SequenceTrack::CallStackDepth) break; { SequenceTrack::CallStack& stack = param.callStack[param.callStackDepth]; stack.address = param.currentAddress; stack.isLoop = false; param.callStackDepth++; param.currentAddress = param.baseAddress + argument1; } break;
        case Command_Jump: param.currentAddress = param.baseAddress + argument1; break;
        case Command_Timebase: player->GetParserParameter().timebase = argument1; break;
        case Command_EnvelopeHold: param.hold = static_cast<u8>(argument1); break;
        case Command_Monophonic: param.isMonophonic = argument1 != 0; if (param.isMonophonic) { track->ReleaseAllChannels(-1); track->FreeAllChannels(); } break;
        case Command_VelocityRange: param.velocityRange = argument1; break;
        case Command_BiquadType: param.biquadType = argument1; break;
        case Command_BiquadValue: param.biquadValue = argument1 / 127.0f; break;
        case Command_Bank: param.bankIndex = argument1; break;
        case Command_ModPhase: param.lfo[0].phase = argument1; break;
        case Command_ModCurve: param.lfo[0].curve = argument1; break;
        case Command_FrontBypass: param.isFrontBypass = argument1 != 0; break;
        case Command_Pan: param.pan.SetTarget(argument1 - 64, argument2); break;
        case Command_Volume: param.volume.SetTarget(argument1, argument2); break;
        case Command_MainVolume: player->GetParserParameter().volume.SetTarget(argument1, argument2); break;
        case Command_Transpose: param.transpose = argument1; break;
        case Command_PitchBend: param.pitchBend.SetTarget(argument1, argument2); break;
        case Command_BendRange: param.bendRange = argument1; break;
        case Command_Priority: param.priority = argument1; break;
        case Command_NoteWait: param.isNoteWait = argument1 != 0; break;
        case Command_Tie: param.isTie = argument1 != 0; track->ReleaseAllChannels(-1); track->FreeAllChannels(); break;
        case Command_Portamento: param.portamentoKey = argument1 + param.transpose; param.isPortamento = true; break;
        case Command_ModDepth: param.lfo[0].depth = static_cast<u8>(argument1) / 128.0f; break;
        case Command_ModSpeed: param.lfo[0].speed = static_cast<u8>(argument1) * (100.0f / 256.0f); break;
        case Command_ModType: param.lfoTarget[0] = argument1; break;
        case Command_ModRange: param.lfo[0].range = argument1; break;
        case Command_PortamentoSwitch: param.isPortamento = argument1 != 0; break;
        case Command_PortamentoTime: param.portamentoTime = argument1; break;
        case Command_Attack: param.attack = argument1; break;
        case Command_Decay: param.decay = argument1; break;
        case Command_Sustain: param.sustain = argument1; break;
        case Command_Release: param.release = argument1; break;
        case Command_LoopStart: if (param.callStackDepth >= SequenceTrack::CallStackDepth) break; { SequenceTrack::CallStack& stack = param.callStack[param.callStackDepth]; stack.address = param.currentAddress; stack.loopCount = argument1; stack.isLoop = true; param.callStackDepth++; } break;
        case Command_Volume2: param.volume2.SetTarget(argument1, argument2); break;
        case Command_PrintVariable: if (isPrintVariableEnabled) { if (argument1 < 0x20) { player->GetVariable(argument1); } else if (argument1 < 0x30) { track->GetVariable(argument1 - 0x20); } } break;
        case Command_SurroundPan: param.surroundPan.SetTarget(argument1, argument2); break;
        case Command_LpfCutoff: param.lpfFrequency = (argument1 - 64) / 64.0f; break;
        case Command_FxSendA: param.fxSend[0] = argument1; break;
        case Command_FxSendB: param.fxSend[1] = argument1; break;
        case Command_MainSend: param.mainSend = argument1; break;
        case Command_InitialPan: param.initialPan = argument1 - 64; break;
        case Command_Mute: track->SetMute(static_cast<SequenceMute>(argument1)); break;
        case Command_FxSendC: param.fxSend[2] = argument1; break;
        case Command_Damper: param.isDamper = static_cast<u8>(argument1) >= 64; break;
        case Command_ModDelay: param.lfo[0].delay = argument1 * 5; break;
        case Command_Tempo: player->GetParserParameter().tempo = Clamp(argument1, 0, 1023); break;
        case Command_SweepPitch: param.sweepPitch = argument1 / 64.0f; break;
        case Command_ModPeriod: { const s16 period = argument1; if (period != 0) { param.lfo[0].speed = 100.0f / period; } else { param.lfo[0].speed = 0.0f; } break; }
        case Command_EnvelopeReset: param.attack = -1; param.decay = -1; param.sustain = -1; param.release = -1; param.hold = 255; break;
        case Command_LoopEnd: {
            if (param.callStackDepth == 0) break; SequenceTrack::CallStack& stack = param.callStack[param.callStackDepth - 1]; if (!stack.isLoop) break;
            u8 count = stack.loopCount; if (count > 0) { count--; if (count == 0) { param.callStackDepth--; break; } } stack.loopCount = count; param.currentAddress = stack.address; break;
        }
        case Command_Return: while (param.callStackDepth > 0) { param.callStackDepth--; if (!param.callStack[param.callStackDepth].isLoop) { param.currentAddress = param.callStack[param.callStackDepth].address; break; } } break;
        }
    } else if (command <= 0xffff) {
        volatile s16* variable = nullptr;
        if ((command & 0xf0) == 0x80 || (command & 0xf0) == 0x90) { if (argument1 < 0x20) { variable = player->GetVariable(argument1); } else if (argument1 < 0x30) { variable = track->GetVariable(argument1 - 0x20); } if (variable == nullptr) return; }
        switch (command & 0xff) {
        case ExtendedCommand_SetVariable: *variable = argument2; break;
        case ExtendedCommand_Add: *variable += argument2; break;
        case ExtendedCommand_Subtract: *variable -= argument2; break;
        case ExtendedCommand_Multiply: *variable *= argument2; break;
        case ExtendedCommand_Divide: if (argument2 != 0) { *variable /= static_cast<s16>(argument2); } break;
        case ExtendedCommand_Shift: if (argument2 >= 0) { *variable <<= argument2; } else { *variable >>= -argument2; } break;
        case ExtendedCommand_Random: { bool isNegative = false; int range = argument2; if (range < 0) { isNegative = true; range = static_cast<s16>(-range); } int random = GetRandom(); random *= range + 1; random >>= 16; if (isNegative) { random = -random; } *variable = random; break; }
        case ExtendedCommand_And: *variable &= argument2; break;
        case ExtendedCommand_Or: *variable |= argument2; break;
        case ExtendedCommand_Xor: *variable ^= argument2; break;
        case ExtendedCommand_Not: *variable = ~argument2; break;
        case ExtendedCommand_Modulo: if (argument2 != 0) { *variable %= argument2; } break;
        case ExtendedCommand_Equal: param.isCompared = *variable == argument2; break;
        case ExtendedCommand_GreaterEqual: param.isCompared = *variable >= argument2; break;
        case ExtendedCommand_Greater: param.isCompared = *variable > argument2; break;
        case ExtendedCommand_LessEqual: param.isCompared = *variable <= argument2; break;
        case ExtendedCommand_Less: param.isCompared = *variable < argument2; break;
        case ExtendedCommand_NotEqual: param.isCompared = *variable != argument2; break;
        case ExtendedCommand_Mod2Curve: param.lfo[1].curve = argument1; break;
        case ExtendedCommand_Mod2Phase: param.lfo[1].phase = argument1; break;
        case ExtendedCommand_Mod2Depth: param.lfo[1].depth = static_cast<u8>(argument1) / 128.0f; break;
        case ExtendedCommand_Mod2Speed: param.lfo[1].speed = static_cast<u8>(argument1) * (100.0f / 256.0f); break;
        case ExtendedCommand_Mod2Type: param.lfoTarget[1] = argument1; break;
        case ExtendedCommand_Mod2Range: param.lfo[1].range = argument1; break;
        case ExtendedCommand_Mod3Curve: param.lfo[2].curve = argument1; break;
        case ExtendedCommand_Mod3Phase: param.lfo[2].phase = argument1; break;
        case ExtendedCommand_Mod3Depth: param.lfo[2].depth = static_cast<u8>(argument1) / 128.0f; break;
        case ExtendedCommand_Mod3Speed: param.lfo[2].speed = static_cast<u8>(argument1) * (100.0f / 256.0f); break;
        case ExtendedCommand_Mod3Type: param.lfoTarget[2] = argument1; break;
        case ExtendedCommand_Mod3Range: param.lfo[2].range = argument1; break;
        case ExtendedCommand_Mod4Curve: param.lfo[3].curve = argument1; break;
        case ExtendedCommand_Mod4Phase: param.lfo[3].phase = argument1; break;
        case ExtendedCommand_Mod4Depth: param.lfo[3].depth = static_cast<u8>(argument1) / 128.0f; break;
        case ExtendedCommand_Mod4Speed: param.lfo[3].speed = static_cast<u8>(argument1) * (100.0f / 256.0f); break;
        case ExtendedCommand_Mod4Type: param.lfoTarget[3] = argument1; break;
        case ExtendedCommand_Mod4Range: param.lfo[3].range = argument1; break;
        case ExtendedCommand_UserProcedure: player->CallUserProcedure(argument1, track); break;
        case ExtendedCommand_Mod2Delay: param.lfo[1].delay = argument1 * 5; break;
        case ExtendedCommand_Mod2Period: { const s16 period = argument1; if (period != 0) { param.lfo[1].speed = 100.0f / period; } else { param.lfo[1].speed = 0.0f; } break; }
        case ExtendedCommand_Mod3Delay: param.lfo[2].delay = argument1 * 5; break;
        case ExtendedCommand_Mod3Period: { const s16 period = argument1; if (period != 0) { param.lfo[2].speed = 100.0f / period; } else { param.lfo[2].speed = 0.0f; } break; }
        case ExtendedCommand_Mod4Delay: param.lfo[3].delay = argument1 * 5; break;
        case ExtendedCommand_Mod4Period: { const s16 period = argument1; if (period != 0) { param.lfo[3].speed = 100.0f / period; } else { param.lfo[3].speed = 0.0f; } break; }
        }
    }
}
// 0x10fa4f0 _ZNK2nn3atk6detail6driver9MmlParser17NoteOnCommandProcEPNS2_16MmlSequenceTrackEiiib
Channel* MmlParser::NoteOnCommandProc(MmlSequenceTrack* track, int key, int velocity, int length, bool isTie) const { return track->NoteOn(key, velocity, length, isTie); }
// 0x10fa510 _ZN2nn3atk6detail6driver9MmlParser18ParseAllocateTrackEPKvjPj
u32 MmlParser::ParseAllocateTrack(const void* base, u32 offset, u32* trackFlags) {
    const u8* p = static_cast<const u8*>(base) + offset;
    if (*p == Command_AllocateTrack) { p++; u32 flags = *p++ << 8; flags |= *p; *trackFlags = flags | 1; return offset + 3; }
    *trackFlags = 1; return offset;
}
// 0x10fa550 _ZN2nn3atk6detail6driver9MmlParserD2Ev
// 0x10fa560 _ZN2nn3atk6detail6driver9MmlParserD0Ev
} } } }
