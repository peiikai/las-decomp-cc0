// The end of an object with four shared pointers that another object keeps. Names are guesses.
#include <memory>

namespace per { template <int N> struct Piece; }
struct Pieces { std::shared_ptr<per::Piece<1>> mA; std::shared_ptr<per::Piece<2>> mB; std::shared_ptr<per::Piece<3>> mC; std::shared_ptr<per::Piece<4>> mD; };
struct PiecesHolder { char _0[0x400]; std::unique_ptr<Pieces> mPieces; void drop(); };
// family 0x0076b20 _ZN12PiecesHolder4dropEv
void PiecesHolder::drop() { mPieces.reset(); }
