struct CurlInfo {
    Result::Easy initialize();
    void         destroy();
    Handle       get_handle();
    Handles      get_handles();
};

Result::Easy CurlInfo::initialize() {
    Result::Easy result = curl_global_init(CURL_GLOBAL_DEFAULT);

    if (result.is_invalid()) {
        printf("%s [ ERROR: %s ] \n", "WARNING. CURLINFO: FAILED TO INITIALIZE", result.get_name().data());
        return result;
    }

    return Result::Easy::NON_ERROR;
}

void CurlInfo::destroy() {
    curl_global_cleanup();
}

Handle CurlInfo::get_handle() {
    return curl_easy_init();
}

Handles CurlInfo::get_handles() {
    return curl_multi_init();
}
