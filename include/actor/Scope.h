// An object that marks a part of a function and does nothing in the released game (guess: for measuring or for messages).
#pragma once
struct Scope { Scope() {} ~Scope(); };
