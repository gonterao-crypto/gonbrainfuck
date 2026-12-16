#pragma once

enum class COMPILERRESULT {
    OK,
    NotFoundLoop,
    NotFoundEnd,
    InvalidCount,
    InvalidToken,
    UndefinedToken
};

enum class DECOMPILERRESULT {
    OK
};


inline const char* GetCOMPILERRESULTStr(COMPILERRESULT a) {
    switch(a) {
        case COMPILERRESULT::OK: return "OK";
        case COMPILERRESULT::NotFoundLoop: return "NotFoundLoop";
        case COMPILERRESULT::NotFoundEnd: return "NotFoundEnd";
        case COMPILERRESULT::InvalidCount: return "InvalidCount";
        case COMPILERRESULT::InvalidToken: return "InvalidToken";
        case COMPILERRESULT::UndefinedToken: return "UndefinedToken";
    }
    return "";
}

inline const char* GetDECOMPILERRESULTStr(DECOMPILERRESULT a) {
    switch(a) {
        case DECOMPILERRESULT::OK: return "OK";
    }
    return "";
}