// Somebody talks: runs an event of the file and goes on when it has ended. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace run {
struct How25 { How25(const How25&); void* mData; void* mCounts; };                             // guess
struct Part25;
struct Parts25 {                                                    // guess
    Parts25() : mPart(nullptr), mCounts(nullptr) {}
    Parts25(Part25* p, void* c) : mPart(p), mCounts(c) {}
    Parts25(const Parts25&);
    Part25* mPart; void* mCounts;
};
struct Speaker25 {
    virtual ~Speaker25();
    void entryInto(NOESCAPE Name* out, const Name& name);
    MAKER Name entry(const Name& name) { Name made(nullptr, 0); entryInto(&made, name); return made; }             // 0x095af30
    std::shared_ptr<Playing<25>> talk(const Name& name, const Name& how);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void vx(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual How25 how();                                            // 0x300
    virtual void v97();
    virtual bool isWanted(const std::shared_ptr<Flow<25>>& flow, const How25& how, const Parts25& part);                    // 0x310
    Parts25 part() { if (mPartCounts) return Parts25((Part25*)mPart, mPartCounts); return Parts25(); }
    Object* mOwner;
    void* mOwnerCounts;                                             // 0x10
    char _18[0x98 - 0x18];
    char mPart[0x20];                                               // 0x98
    void* mPartCounts;                                              // 0xb8
    char _c0[0x1f8 - 0xc0];
    std::shared_ptr<File<25>> mFile;                                // 0x1f8
    char _208[0x280 - 0x208];
    std::shared_ptr<Flow<25>> mFlow;                                // 0x280
};
struct Then25 { std::shared_ptr<Owner<25>> mOwner; void operator()(Tag<25>) const; };
// family 0x094a510 _ZN3run9Speaker254talkERK4NameS3_
USED std::shared_ptr<Playing<25>> Speaker25::talk(const Name& name, const Name& what) {
    Flows<25>& flows = Flows<25>::instance();
    Name entry = this->entry(name);
    if (!entry.size()) return nullptr;
    mFlow = makeFlow<25>(mFile, entry);
    if (!mFlow) return nullptr;
    How25 how = this->how();
    Parts25 part = this->part();
    if (!isWanted(mFlow, how, part)) return nullptr;
    std::shared_ptr<Playing<25>> playing = flows.play(mFlow, what);
    if (!playing) return nullptr;
    std::shared_ptr<Owner<25>> owner = ownerOf<25>(mOwner, mOwnerCounts);
    After<Tag<25>>::end(playing, Then25{owner});
    return playing;
}
}
