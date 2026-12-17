Curl::Result::Multi Curl::Handle::Multi::destroy() {
    if (this->is_valid()) {
        Result::Multi result = curl_multi_cleanup(this->handle);

        this->handle = nullptr;

        if (result.is_invalid()) {
            logger.warning("MULTI HANDLE : FAILED TO DESTROY", "ERROR: {}", result.get_name());
            return result;
        }
    }

    return Error::Multi::NonError;
}

template<typename... Types>
Curl::Result::Multi Curl::Handle::Multi::set_option(Option::Multi option, Types&&... args) {
    Result::Multi result = curl_multi_setopt(this->handle, static_cast<CURLMoption>(option), args...);

    if (result.is_invalid())
        logger.warning("MULTI HANDLE : FAILED TO SET OPTION", "ERROR: {}", result.get_name());

    return result;
}

Curl::Result::Multi Curl::Handle::Multi::add_handle(Handle::Easy& handle) {
    Result::Multi result = curl_multi_add_handle(this->handle, handle);

    if (result.is_invalid())
        logger.warning("MULTI HANDLE : FAILED TO ADD EASY HANDLE", "ERROR: {}", result.get_name());

    return result;
}

std::pair<Curl::Result::Multi, int> Curl::Handle::Multi::perform() {
    std::pair<Result::Multi, int> output { Error::Multi::NonError, 0 };

    output.first = curl_multi_perform(this->handle, &output.second);

    if (output.first.is_invalid())
        logger.warning("MULTI SOCKET : FAILED TO PERFORM", "ERROR: {}", output.first.get_name());

    return output;
}

std::pair<Curl::Result::Multi, int> Curl::Handle::Multi::poll(int milliseconds) {
    std::pair<Result::Multi, int> output { Error::Multi::NonError, 0 };

    output.first = curl_multi_poll(this->handle, nullptr, 0, milliseconds, &output.second);

    if (output.first.is_invalid())
        logger.warning("MULTI SOCKET : FAILED TO POLL", "ERROR: {}", output.first.get_name());

    return output;
}

std::pair<Curl::Handle::Multi::Message, int> Curl::Handle::Multi::get_info() {
    std::pair<Handle::Multi::Message, int> output {};

    output.first.p_message = curl_multi_info_read(this->handle, &output.second);

    if (output.first.is_invalid())
        logger.warning("MULTI SOCKET : FAILED TO GET INFO ABOUT EASY HANDLE", "");

    return output;
}
