#pragma once

enum class COMPILERRESULT {
    OK,
    NotFoundLoop,
    NotFoundEnd,
    OOK_InvalidOOKCount,
    OOK_InvalidToken,
    OOK_UndefinedQQ
};

enum class DECOMPILERRESULT {
    OK
};


inline const char* GetCOMPILERRESULTStr(COMPILERRESULT a) {
    switch(a) {
        case COMPILERRESULT::OK: return "OK";
        case COMPILERRESULT::NotFoundLoop: return "NotFoundLoop";
        case COMPILERRESULT::NotFoundEnd: return "NotFoundEnd";
        case COMPILERRESULT::OOK_InvalidOOKCount: return "OOK_InvalidOOKCount";
        case COMPILERRESULT::OOK_InvalidToken: return "OOK_InvalidToken";
        case COMPILERRESULT::OOK_UndefinedQQ: return "OOK_UndefinedQQ";
    }
    return "";
}

inline const char* GetDECOMPILERRESULTStr(DECOMPILERRESULT a) {
    switch(a) {
        case DECOMPILERRESULT::OK: return "OK";
    }
    return "";
}