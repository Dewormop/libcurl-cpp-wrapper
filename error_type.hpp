struct Result {
    struct Easy;
    struct Multi;

    enum class Type {
        UNDEFINED,
        SYSTEM,
        EASY,
        MULTI
    };

    using Value = int;
};

struct Result::Easy {
    enum Type : Result::Value {
        NON_ERROR                = CURLE_OK,
        UNSUPPORTED_PROTOCOL     = CURLE_UNSUPPORTED_PROTOCOL,
        FAILED_TO_INIT           = CURLE_FAILED_INIT,
        INVALID_URL_FORMAT       = CURLE_URL_MALFORMAT,
        NOT_BUILT_IN             = CURLE_NOT_BUILT_IN,
        COULDNT_RESOLVE_PROXY    = CURLE_COULDNT_RESOLVE_PROXY,
        COULDNT_RESOLVE_HOST     = CURLE_COULDNT_RESOLVE_HOST,
        COULDNT_CONNECT          = CURLE_COULDNT_CONNECT,
        WEIRD_SERVER_REPLY       = CURLE_WEIRD_SERVER_REPLY,
        REMOTE_ACCESS_DENIED     = CURLE_REMOTE_ACCESS_DENIED,
        FTP_ACCEPT_FAILED        = CURLE_FTP_ACCEPT_FAILED,
        FTP_WEIRD_PASS_REPLY     = CURLE_FTP_WEIRD_PASS_REPLY,
        FTP_ACCEPT_TIMEOUT       = CURLE_FTP_ACCEPT_TIMEOUT,
        FTP_WEIRD_PASV_REPLY     = CURLE_FTP_WEIRD_PASV_REPLY,
        FTP_WEIRD_227_FORMAT     = CURLE_FTP_WEIRD_227_FORMAT,
        FTP_CANT_GET_HOST        = CURLE_FTP_CANT_GET_HOST,
        HTTP2                    = CURLE_HTTP2,
        FTP_COULDNT_SET_TYPE     = CURLE_FTP_COULDNT_SET_TYPE,
        PARTIAL_FILE             = CURLE_PARTIAL_FILE,
        FTP_COULDNT_RETR_FILE    = CURLE_FTP_COULDNT_RETR_FILE,
        QUOTE_ERROR              = CURLE_QUOTE_ERROR,
        HTTP_RETURNED_ERROR      = CURLE_HTTP_RETURNED_ERROR,
        WRITE_ERROR              = CURLE_WRITE_ERROR,
        UPLOAD_FAILED            = CURLE_UPLOAD_FAILED,
        READ_ERROR               = CURLE_READ_ERROR,
        OUT_OF_MEMORY            = CURLE_OUT_OF_MEMORY,
        OPERATION_TIMEDOUT       = CURLE_OPERATION_TIMEDOUT,
        FTP_PORT_FAILED          = CURLE_FTP_PORT_FAILED,
        FTP_COULDNT_USE_REST     = CURLE_FTP_COULDNT_USE_REST,
        RANGE_ERROR              = CURLE_RANGE_ERROR,
        SSL_CONNECT_ERROR        = CURLE_SSL_CONNECT_ERROR,
        BAD_DOWNLOAD_RESUME      = CURLE_BAD_DOWNLOAD_RESUME,
        FILE_COULDNT_READ_FILE   = CURLE_FILE_COULDNT_READ_FILE,
        LDAP_CANNOT_BIND         = CURLE_LDAP_CANNOT_BIND,
        LDAP_SEARCH_FAILED       = CURLE_LDAP_SEARCH_FAILED,
        ABORTED_BY_CALLBACK      = CURLE_ABORTED_BY_CALLBACK,
        BAD_FUNCTION_ARGUMENT    = CURLE_BAD_FUNCTION_ARGUMENT,
        INTERFACE_FAILED         = CURLE_INTERFACE_FAILED,
        TOO_MANY_REDIRECTS       = CURLE_TOO_MANY_REDIRECTS,
        UNKNOWN_OPTION           = CURLE_UNKNOWN_OPTION,
        INVALID_SETOPT_OPTION    = CURLE_SETOPT_OPTION_SYNTAX,
        GOT_NOTHING              = CURLE_GOT_NOTHING,
        SSL_ENGINE_NOTFOUND      = CURLE_SSL_ENGINE_NOTFOUND,
        SSL_ENGINE_SETFAILED     = CURLE_SSL_ENGINE_SETFAILED,
        SEND_ERROR               = CURLE_SEND_ERROR,
        RECV_ERROR               = CURLE_RECV_ERROR,
        SSL_CERTPROBLEM          = CURLE_SSL_CERTPROBLEM,
        SSL_CIPHER               = CURLE_SSL_CIPHER,
        PEER_FAILED_VERIFICATION = CURLE_PEER_FAILED_VERIFICATION,
        BAD_CONTENT_ENCODING     = CURLE_BAD_CONTENT_ENCODING,
        FILESIZE_EXCEEDED        = CURLE_FILESIZE_EXCEEDED,
        USE_SSL_FAILED           = CURLE_USE_SSL_FAILED,
        SEND_FAIL_REWIND         = CURLE_SEND_FAIL_REWIND,
        SSL_ENGINE_INITFAILED    = CURLE_SSL_ENGINE_INITFAILED,
        LOGIN_DENIED             = CURLE_LOGIN_DENIED,
        TFTP_NOTFOUND            = CURLE_TFTP_NOTFOUND,
        TFTP_PERM                = CURLE_TFTP_PERM,
        REMOTE_DISK_FULL         = CURLE_REMOTE_DISK_FULL,
        TFTP_ILLEGAL             = CURLE_TFTP_ILLEGAL,
        TFTP_UNKNOWNID           = CURLE_TFTP_UNKNOWNID,
        REMOTE_FILE_EXISTS       = CURLE_REMOTE_FILE_EXISTS,
        TFTP_NOSUCHUSER          = CURLE_TFTP_NOSUCHUSER,
        SSL_CACERT_BADFILE       = CURLE_SSL_CACERT_BADFILE,
        REMOTE_FILE_NOT_FOUND    = CURLE_REMOTE_FILE_NOT_FOUND,
        SSH                      = CURLE_SSH,
        SSL_SHUTDOWN_FAILED      = CURLE_SSL_SHUTDOWN_FAILED,
        NOT_READY                = CURLE_AGAIN,
        SSL_CRL_BADFILE          = CURLE_SSL_CRL_BADFILE,
        SSL_ISSUER_ERROR         = CURLE_SSL_ISSUER_ERROR,
        FTP_PRET_FAILED          = CURLE_FTP_PRET_FAILED,
        RTSP_CSEQ_ERROR          = CURLE_RTSP_CSEQ_ERROR,
        RTSP_SESSION_ERROR       = CURLE_RTSP_SESSION_ERROR,
        FTP_BAD_FILE_LIST        = CURLE_FTP_BAD_FILE_LIST,
        CHUNK_FAILED             = CURLE_CHUNK_FAILED,
        NO_CONNECTION_AVAILABLE  = CURLE_NO_CONNECTION_AVAILABLE,
        SSL_PINNEDPUBKEYNOTMATCH = CURLE_SSL_PINNEDPUBKEYNOTMATCH,
        SSL_INVALIDCERTSTATUS    = CURLE_SSL_INVALIDCERTSTATUS,
        HTTP2_STREAM             = CURLE_HTTP2_STREAM,
        RECURSIVE_API_CALL       = CURLE_RECURSIVE_API_CALL,
        AUTH_ERROR               = CURLE_AUTH_ERROR,
        HTTP3                    = CURLE_HTTP3,
        QUIC_CONNECT_ERROR       = CURLE_QUIC_CONNECT_ERROR,
        PROXY                    = CURLE_PROXY,
        SSL_CLIENTCERT           = CURLE_SSL_CLIENTCERT,
        UNRECOVERABLE_POLL       = CURLE_UNRECOVERABLE_POLL,
        TOO_LARGE                = CURLE_TOO_LARGE,
        ECH_REQUIRED             = CURLE_ECH_REQUIRED,
        LAST                     = CURL_LAST,
    };

    Type type;

    Easy(Type);
    Easy(CURLcode);

    operator Result::Value();

    bool operator == (Type);
    bool operator == (CURLcode);

    bool is_invalid();

    std::string_view get_name();
};

Result::Easy::Easy(Type type) {
    this->type = type;
}

Result::Easy::Easy(CURLcode code) {
    this->type = static_cast<Type>(code);
}

Result::Easy::operator Result::Value() {
    return this->type;
}

bool Result::Easy::operator == (Type type) {
    return this->type == type;
}

bool Result::Easy::operator == (CURLcode code) {
    return this->type == static_cast<Type>(code);
}

bool Result::Easy::is_invalid() {
    return this->type != Type::NON_ERROR;
}

std::string_view Result::Easy::get_name() {
    return curl_easy_strerror(static_cast<CURLcode>(this->type));
}

//
//
//
//
//

struct Result::Multi {
    enum Type : Result::Value {
        CALL_MULTI_PERFORM     = CURLM_CALL_MULTI_PERFORM,
        NON_ERROR              = CURLM_OK,
        BAD_HANDLE             = CURLM_BAD_HANDLE,
        BAD_EASY_HANDLE        = CURLM_BAD_EASY_HANDLE,
        OUT_OF_MEMORY          = CURLM_OUT_OF_MEMORY,
        INTERNAL_ERROR         = CURLM_INTERNAL_ERROR,
        BAD_SOCKET             = CURLM_BAD_SOCKET,
        UNKNOWN_OPTION         = CURLM_UNKNOWN_OPTION,
        ADDED_ALREADY          = CURLM_ADDED_ALREADY,
        RECURSIVE_API_CALL     = CURLM_RECURSIVE_API_CALL,
        WAKEUP_FAILURE         = CURLM_WAKEUP_FAILURE,
        BAD_FUNCTION_ARGUMENT  = CURLM_BAD_FUNCTION_ARGUMENT,
        ABORTED_BY_CALLBACK    = CURLM_ABORTED_BY_CALLBACK,
        UNRECOVERABLE_POLL     = CURLM_UNRECOVERABLE_POLL,
        LAST                   = CURLM_LAST
    };

    Type type;

    Multi(Type);
    Multi(CURLMcode);

    operator Result::Value();

    bool operator == (Type);
    bool operator == (CURLMcode);

    bool is_invalid();

    std::string_view get_name();
};

Result::Multi::Multi(Type type) {
    this->type = type;
}

Result::Multi::Multi(CURLMcode code) {
    this->type = static_cast<Type>(code);
}

Result::Multi::operator Result::Value() {
    return this->type;
}

bool Result::Multi::operator == (Type type) {
    return this->type == type;
}

bool Result::Multi::operator == (CURLMcode code) {
    return this->type == static_cast<Type>(code);
}

bool Result::Multi::is_invalid() {
    return this->type != Type::NON_ERROR;
}

std::string_view Result::Multi::get_name() {
    return curl_multi_strerror(static_cast<CURLMcode>(this->type));
}
