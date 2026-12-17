void Curl::Handle::Easy::destroy() {
    if (this->is_valid()) {
        curl_easy_cleanup(this->handle);

        this->handle = nullptr;
    }
}

template<typename... Types>
Curl::Result::Easy Curl::Handle::Easy::set_option(Option::Easy option, Types&&... args) {
    Result::Easy result = curl_easy_setopt(this->handle, static_cast<CURLoption>(option), args...);

    if (result.is_invalid())
        logger.warning("EASY HANDLE : FAILED TO SET OPTION", "ERROR: {}", result.get_name());

    return result;
}

Curl::Result::Easy Curl::Handle::Easy::perform() {
    Result::Easy result = curl_easy_perform(this->handle);

    if (result.is_invalid())
        logger.warning("EASY HANDLE : FAILED TO PERFORM", "ERROR: {}", result.get_name());

    return result;
}
