// build: lto
// Callbacks that keep a weak pointer to their object and call one of its virtual functions. Names are guesses.
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
struct Responder : Object {
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142();
};
struct Response {
    std::weak_ptr<Responder> mObject;
    template <void (Responder::*F)()> __attribute__((used)) void call() const {
        auto object = mObject.lock();
        if (isAlive(object)) (object.get()->*F)();
    }
};
template void Response::call<&Responder::v142>() const;           // 0x470
template void Response::call<&Responder::v141>() const;           // 0x468
template void Response::call<&Responder::v140>() const;           // 0x460
template void Response::call<&Responder::v138>() const;           // 0x450
template void Response::call<&Responder::v137>() const;           // 0x448
}
// family 0x0892b10 _ZNK3per8Response4callIXadL_ZNS_9Responder4v142EvEEEEvv
// family 0x0892e20 _ZNK3per8Response4callIXadL_ZNS_9Responder4v141EvEEEEvv
// family 0x0893130 _ZNK3per8Response4callIXadL_ZNS_9Responder4v140EvEEEEvv
// family 0x08939b0 _ZNK3per8Response4callIXadL_ZNS_9Responder4v138EvEEEEvv
// family 0x0893cc0 _ZNK3per8Response4callIXadL_ZNS_9Responder4v137EvEEEEvv
