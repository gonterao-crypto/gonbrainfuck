#include "class.hpp"
#include <iostream>

INTERPRETERTAPECELL BRAINFUCKINTERPRETER::NowCellRead() {
    return mCells[mPtr];
}
INTERPRETERTAPECELL BRAINFUCKINTERPRETER::NextCellRead() {
    return mCells[mPtr + 1];
}
void BRAINFUCKINTERPRETER::NowCellWrite(uint8_t data) {
    mCells[mPtr].Data = data;
}

void BRAINFUCKINTERPRETER::Start() {
    if (mIsJPBrainCrash) {
        mCells[0].Data = 'H';
        mCells[1].Data = 'e';
        mCells[2].Data = 'l';
        mCells[3].Data = 'l';
        mCells[4].Data = 'o';
        mCells[5].Data = ',';
        mCells[6].Data = ' ';
        mCells[7].Data = 'w';
        mCells[8].Data = 'o';
        mCells[9].Data = 'r';
        mCells[10].Data = 'l';
        mCells[11].Data = 'd';
        mCells[12].Data = '!';
    }
    while (mPc < mInstructions.size()) {
        INTERPRETERINSTRUCTION& n = mInstructions[mPc];
        if (n.Type == INTERPRETERINSTRUCTIONTYPE::PTRINC) {
            ++mPtr;
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::PTRDEC) {
            --mPtr;
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::INC) {
            NowCellWrite( (NowCellRead().Data) + 1 );
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::DEC) {
            NowCellWrite( (NowCellRead().Data) - 1 );
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::OUT) {
            if (mpOutStream) {
                (*mpOutStream) << NowCellRead().Data;
            }
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::IN) {
            if (mpInStream) {
                int c = (*mpInStream).get();
                if (c == EOF) {
                    if (mIsIn255Mode) {
                        NowCellWrite(255);
                    } else {
                        NowCellWrite(0);
                    }
                } else {
                    NowCellWrite(s_c<uint8_t>(c));
                }
            }
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::LOOP) {
            if (NowCellRead().Data == 0) {
                mPc = n.Arg;
            }
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::END) {
            if (NowCellRead().Data != 0) {
                mPc = n.Arg;
            }
        }
        if (mIsJPBrainCrash) {
            if (n.Type == INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_AND) {
                NowCellWrite( NowCellRead().Data & NextCellRead().Data );
            } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_OR) {
                NowCellWrite( NowCellRead().Data | NextCellRead().Data );
            } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_XOR) {
                NowCellWrite( NowCellRead().Data ^ NextCellRead().Data );
            } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_NOT) {
                NowCellWrite( ~NowCellRead().Data );
            }
        }
        if (mIsGonextMode) {
            if (n.Type == INTERPRETERINSTRUCTIONTYPE::GONEXT_BRK) {
                if (mBRKFunc != nullptr) {
                    bool r = mBRKFunc({mPc, mPtr, NowCellRead().Data, this});
                    if (r == false) {
                        return;
                    }
                }
            }
        }

        ++mPc;
    }
    if (mIsJPBrainCrash) {
        while (mPtr < mCells.size() && NowCellRead().Data != 0) {
            if (mpOutStream) {
                (*mpOutStream) << NowCellRead().Data;
            }
            ++mPtr;
        }
    }
}