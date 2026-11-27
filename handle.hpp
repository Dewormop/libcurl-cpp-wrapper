struct Handle {
    struct Option {
        enum class Easy;
        enum class Multi;
    };

    CURL* handle = nullptr;

    Handle(CURL* handle);
    ~Handle();
    Result::Easy destroy();

    operator CURL*();

    template<typename... Types> Result::Easy set_option(Option::Easy, Types&&...);
    void reset_options();

    Result::Easy perform();

    bool is_invalid();
};

#include "options.hpp"

Handle::Handle(CURL* handle) {
    this->handle = handle;
}

Handle::~Handle() {
    if (!this->is_invalid()) {
        curl_easy_cleanup(this->handle);

        this->handle = nullptr;
    }
}

Result::Easy Handle::destroy() {
    this->~Handle();

    return Result::Easy::NON_ERROR;
}

Handle::operator CURL*() {
    return this->handle;
}

template<typename... Types>
Result::Easy Handle::set_option(Option::Easy option, Types&&... args) {
    Result::Easy result = curl_easy_setopt(this->handle, static_cast<CURLoption>(option), args...);

    if (result.is_invalid()) {
        printf("%s [ ERROR: %s ] \n", "WARNING. HANDLE: IN FUNCTION \"set_option\" FAILED TO SET OPTION", result.get_name().data());
        return result;
    }

    return Result::Easy::NON_ERROR;
}

void Handle::reset_options() {
    curl_easy_reset(this->handle);
}

Result::Easy Handle::perform() {
    Result::Easy result = curl_easy_perform(this->handle);

    if (result.is_invalid()) {
        printf("%s [ ERROR: %s ]\n", "WARNING. HANDLE: IN FUNCTION \"perform\" FAILED TO PERFORM", result.get_name().data());
        return result;
    }

    return Result::Easy::NON_ERROR;
}

bool Handle::is_invalid() {
    return this->handle == nullptr;
}
