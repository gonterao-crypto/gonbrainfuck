#pragma once

enum class COMPILERRESULT {
    OK,
    NotFoundLoop,
    NotFoundEnd
};

inline const char* GetCOMPILERRESULTStr(COMPILERRESULT a) {
    switch(a) {
        case COMPILERRESULT::OK: { return "OK"; }
        case COMPILERRESULT::NotFoundLoop: { return "NotFoundLoop"; }
        case COMPILERRESULT::NotFoundEnd: { return "NotFoundEnd"; }
    }
    return "";
}

enum class CONVERTRESULT {
    OK,
    InvalidTokenCount,
    InvalidToken,
    UndefinedToken
};


constexpr inline const char* GetConvertResultStr(const CONVERTRESULT a) {
    switch (a) {
        case CONVERTRESULT::OK: { return "OK"; }
        case CONVERTRESULT::InvalidTokenCount: { return "InvalidTokenCount"; }
        case CONVERTRESULT::InvalidToken: { return "InvalidToken"; }
        case CONVERTRESULT::UndefinedToken: { return "UndefinedToken"; }
    }

    return "";
}