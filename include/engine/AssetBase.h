#pragma once
// A file that is loaded: the base of what the loaders make. Names are ours.
#include "engine/AssetBuffer.h"

namespace engine {
struct AssetFileNames { AssetKey mUnknown0, mKey; };        // size 0x40
class AssetBase : public AssetStoppableJob, public std::enable_shared_from_this<AssetBase> {
public:
    explicit AssetBase(const AssetFileNames& names);        // 0xfb8f10
    virtual ~AssetBase();                                   // 0xfb9120
    virtual AssetEventAdder* getEvent();                    // 0x95020
    virtual bool isDone() const;                            // 0x95110
    virtual std::shared_ptr<AssetState> getFile() const;    // 0x95120: itself
    virtual bool isKind(const AssetType& type) const = 0;   // +0x28
    virtual const AssetType& getType() const = 0;
    virtual const AssetId& getLoaderId() const = 0;
    virtual void stop();                                    // 0x952a0
    virtual bool isStopped() const;                         // 0x952b0
    AssetFileNames mNames;              // +0x18
    std::atomic<bool> mCancelled{false};                    // +0x58
    std::atomic<bool> mUnknown59{false};
};
}  // namespace engine
