// nn::atk::detail::driver::SequenceTrack (one of the 16 tracks of a sequence sound), the parser for the commands of a compiled sequence (Mml) and what
// allocates tracks. The names follow older sound libraries of the same family, most members are guesses.
#pragma once
#include "sdk/atk_Channel.h"
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
u16 GetRandom();                                                           // 0x110af60
namespace driver {
class SequenceSoundPlayer; class MmlParser;
struct NoteOnInfo { int programNo, key, velocity, length, initialPan, priority; Channel::Callback callback; void* callbackArgument; void* outputReceiver; int updateType; };   // 0x38 bytes
class NoteOnCallback { public: virtual ~NoteOnCallback() {} virtual Channel* NoteOn(SequenceSoundPlayer* player, u8 bankIndex, const NoteOnInfo& info) = 0; };
enum SequenceMute { SequenceMute_Off, SequenceMute_NoStop, SequenceMute_Release, SequenceMute_Stop };
class SequenceTrack {                                                      // table 0x1c53b68, 0x1e8 bytes
public:
    enum ParseResult { ParseResult_Continue, ParseResult_Finish }; enum { CallStackDepth = 10, VariableCount = 16, LfoCount = 4, FxBusCount = 3, DefaultPriority = 64, DefaultKey = 60, DefaultBendRange = 2, MaxEnvelopeValue = 127, PauseReleaseValue = 127, MuteReleaseValue = 126 };
    struct CallStack { bool isLoop; u8 loopCount; const u8* address; };    // 0x10 bytes
    struct ParserTrackParam {                                              // at 0x68, 0x150 bytes
        const u8* baseAddress; const u8* currentAddress; bool isCompared, isNoteWait, isTie, isMonophonic; CallStack callStack[CallStackDepth]; u8 callStackDepth; bool isFrontBypass, isMuted, isSilent;   // 0, 8, 0x10, 0x18, 0xb8
        int wait; bool isNoteFinishWait, isPortamento, isDamper; u8 bankIndex; int programNo; float sweepPitch;                                                  // 0xbc, 0xc0, 0xc4, 0xc8
        MoveValue<u8, s16> volume, volume2; MoveValue<s8, s16> pan, surroundPan, pitchBend; CurveLfoParameter lfo[LfoCount]; u8 lfoTarget[LfoCount];              // 0xcc, 0xd2, 0xd8, 0xde, 0xe4, 0xec, 0x12c
        u8 velocityRange, bendRange; s8 initialPan; u8 p19b; s8 transpose; u8 priority, portamentoKey, portamentoTime; s8 attack, decay, sustain, release; s16 hold; s8 biquadType;   // 0x130 .. 0x13e
        u8 mainSend, fxSend[FxBusCount]; float lpfFrequency, biquadValue; u32 outputLine;                                                                          // 0x13f, 0x140, 0x144, 0x148, 0x14c
    };
    SequenceTrack(); virtual ~SequenceTrack(); virtual ParseResult Parse(bool isNoteOnEnabled) = 0;   // 0x10fa760, 0x10fa940
    void InitializeParameter(); void SetSequenceData(const void* data, int offset); void Open(); void Close();   // 0x10fa800, 0x10faa20, 0x10faa30, 0x10fa9b0
    int ParseNextTick(bool isNoteOnEnabled); void UpdateChannelLength(); void UpdateChannelParameter(); void StopAllChannels(); void ReleaseAllChannels(int release); void PauseAllChannels(bool isPaused); void FreeAllChannels();   // 0x10fabb0, 0x10fab10, 0x10fadb0, 0x10faa50, 0x10fb2c0, 0x10faad0
    static void ChannelCallback(Channel* channel, Channel::CallbackStatus status, void* argument); Channel* NoteOn(int key, int velocity, int length, bool isTie);   // 0x10fb330, 0x10fb5c0
    void SetMute(SequenceMute mute); void SetSilence(bool isSilent, int fadeTime); void SetBiquadFilter(int type, float value); void SetBankIndex(int index); void SetTranspose(s8 value); void SetVelocityRange(u8 value); void SetOutputLine(u32 value); void SetChannelMix(u32 channel, int index, float value);   // 0x10fb3b0 .. 0x10fb570
    void SetVariable(int index, s16 value); volatile s16* GetVariable(int index); void SetPlayerTrackNo(int value);   // 0x10fb590, 0x10fb5a0, 0x10fa750
    void SetPlayer(SequenceSoundPlayer* p) { player = p; } SequenceSoundPlayer* GetPlayer() const { return player; } ParserTrackParam& GetParameter() { return param; } bool IsOpened() const { return isOpened; } const u8* GetBaseAddress() const { return param.baseAddress; } Channel* GetLastChannel() const { return channelList; }
    void SetVolume(float value) { volume = value; } void SetPitch(float value) { pitch = value; } void SetLpfFrequency(float value) { param.lpfFrequency = value; } void SetOutputVolume(float value) { output.volume = value; } void SetPan(float value) { output.pan = value; } void SetSurroundPan(float value) { output.surroundPan = value; } void SetMainSend(float value) { output.sends[0] = value; } void SetFxSend(int bus, float value) { output.sends[bus + 1] = value; }
protected:
    u8 playerTrackNo; bool isOpened, isMuteFixed; float volume, pitch, panRange; ChannelOutputParameter output; ParserTrackParam param; volatile s16 variables[VariableCount]; SequenceSoundPlayer* player; Channel* channelList;   // 8, 9, 0xa, 0xc, 0x10, 0x14, 0x18, 0x68, 0x1b8, 0x1d8, 0x1e0
};
class SequenceTrackAllocator { public: virtual ~SequenceTrackAllocator() {} virtual SequenceTrack* AllocTrack(SequenceSoundPlayer* player) = 0; virtual void FreeTrack(SequenceTrack* track) = 0; virtual int GetAllocatableTrackCount() const = 0; };
class MmlSequenceTrack : public SequenceTrack {                            // table 0x1c53ae8, 0x1f0 bytes
public:
    MmlSequenceTrack(); virtual ParseResult Parse(bool isNoteOnEnabled); void SetParser(const MmlParser* p) { parser = p; }   // 0x10f9460, 0x10f9490
private:
    const MmlParser* parser;                                               // 0x1e8
};
class MmlSequenceTrackAllocator : public SequenceTrackAllocator {          // table 0x1c53a88, 0x28 bytes
public:
    explicit MmlSequenceTrackAllocator(MmlParser* p) : parser(p) {} virtual ~MmlSequenceTrackAllocator() {} virtual SequenceTrack* AllocTrack(SequenceSoundPlayer* player); virtual void FreeTrack(SequenceTrack* track); virtual int GetAllocatableTrackCount() const;   // 0x10f9370, 0x10f93c0, 0x10f9450
    int Create(void* buffer, size_t size); void Destroy();                 // 0x10f9410, 0x10f9420
private:
    MmlParser* parser; Pool<MmlSequenceTrack> pool;                        // 8, 0x10
};
class MmlParser {                                                          // table 0x1c53b28
public:
    enum Command { Command_Wait = 0x80, Command_Program = 0x81, Command_OpenTrack = 0x88, Command_Jump = 0x89, Command_Call = 0x8a, Command_Random = 0xa0, Command_Variable = 0xa1, Command_If = 0xa2, Command_Time = 0xa3, Command_TimeRandom = 0xa4, Command_TimeVariable = 0xa5,
        Command_Timebase = 0xb0, Command_EnvelopeHold, Command_Monophonic, Command_VelocityRange, Command_BiquadType, Command_BiquadValue, Command_Bank, Command_ModPhase = 0xbd, Command_ModCurve, Command_FrontBypass, Command_Pan = 0xc0, Command_Volume, Command_MainVolume, Command_Transpose, Command_PitchBend, Command_BendRange, Command_Priority, Command_NoteWait, Command_Tie, Command_Portamento, Command_ModDepth, Command_ModSpeed, Command_ModType, Command_ModRange, Command_PortamentoSwitch, Command_PortamentoTime,
        Command_Attack = 0xd0, Command_Decay, Command_Sustain, Command_Release, Command_LoopStart, Command_Volume2, Command_PrintVariable, Command_SurroundPan, Command_LpfCutoff, Command_FxSendA, Command_FxSendB, Command_MainSend, Command_InitialPan, Command_Mute, Command_FxSendC, Command_Damper,
        Command_ModDelay = 0xe0, Command_Tempo = 0xe1, Command_SweepPitch = 0xe3, Command_ModPeriod = 0xe4, Command_Extended = 0xf0, Command_EnvelopeReset = 0xfb, Command_LoopEnd = 0xfc, Command_Return = 0xfd, Command_AllocateTrack = 0xfe, Command_Finish = 0xff };
    enum ExtendedCommand { ExtendedCommand_SetVariable = 0x80, ExtendedCommand_Add, ExtendedCommand_Subtract, ExtendedCommand_Multiply, ExtendedCommand_Divide, ExtendedCommand_Shift, ExtendedCommand_Random, ExtendedCommand_And, ExtendedCommand_Or, ExtendedCommand_Xor, ExtendedCommand_Not, ExtendedCommand_Modulo,
        ExtendedCommand_Equal = 0x90, ExtendedCommand_GreaterEqual, ExtendedCommand_Greater, ExtendedCommand_LessEqual, ExtendedCommand_Less, ExtendedCommand_NotEqual, ExtendedCommand_Mod2Curve = 0xa0, ExtendedCommand_Mod2Phase, ExtendedCommand_Mod2Depth, ExtendedCommand_Mod2Speed, ExtendedCommand_Mod2Type, ExtendedCommand_Mod2Range, ExtendedCommand_Mod3Curve, ExtendedCommand_Mod3Phase, ExtendedCommand_Mod3Depth, ExtendedCommand_Mod3Speed, ExtendedCommand_Mod3Type, ExtendedCommand_Mod3Range,
        ExtendedCommand_Mod4Curve, ExtendedCommand_Mod4Phase, ExtendedCommand_Mod4Depth, ExtendedCommand_Mod4Speed, ExtendedCommand_Mod4Type, ExtendedCommand_Mod4Range, ExtendedCommand_UserProcedure = 0xe0, ExtendedCommand_Mod2Delay, ExtendedCommand_Mod2Period, ExtendedCommand_Mod3Delay, ExtendedCommand_Mod3Period, ExtendedCommand_Mod4Delay, ExtendedCommand_Mod4Period };
    enum ArgumentType { ArgumentType_None, ArgumentType_U8, ArgumentType_S16, ArgumentType_Variable, ArgumentType_Random, ArgumentType_Register };
    virtual ~MmlParser() {} virtual void CommandProc(MmlSequenceTrack* track, u32 command, int argument1, int argument2) const; virtual Channel* NoteOnCommandProc(MmlSequenceTrack* track, int key, int velocity, int length, bool isTie) const;   // 0x10f9b20, 0x10fa4f0
    SequenceTrack::ParseResult Parse(MmlSequenceTrack* track, bool isNoteOnEnabled) const; int ReadArgument(const u8** pointer, SequenceSoundPlayer* player, SequenceTrack* track, ArgumentType type) const;   // 0x10f94e0, 0x10f9990
    static u32 ParseAllocateTrack(const void* base, u32 offset, u32* trackFlags);   // 0x10fa510
    static bool isPrintVariableEnabled;
private:
    u8 ReadByte(const u8** pointer) const { return *(*pointer)++; } u16 Read16(const u8** pointer) const { u16 value = ReadByte(pointer); value |= ReadByte(pointer) << 8; return value; }
    u32 Read24(const u8** pointer) const { u32 value = ReadByte(pointer); value |= ReadByte(pointer) << 8; value |= ReadByte(pointer) << 16; return value; }
};
class Bank {                                                               // 1 byte, the name is ours: starts the channel for a note with the wave of a bank
public:
    Bank(); ~Bank(); Channel* NoteOn(const BankFileReader& bank, const WaveArchiveFileReader& waveArchive, const NoteOnInfo& info);   // 0x10fa570, 0x10fa580, 0x10fa590
};
float ConvertVelocityToVolume(u8 velocity);                                // 0x10fa730
} } } }
