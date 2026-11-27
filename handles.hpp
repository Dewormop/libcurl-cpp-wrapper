struct Handles {
    struct Message {
        CURLMsg* p_message = nullptr;

        CURLMsg* operator -> ();

        bool is_valid();
    };

    CURLM* handle = nullptr;

    Handles(CURLM* handle);
    ~Handles();
    Result::Multi destroy();

    template<typename... Types> Result::Multi set_option(Handle::Option::Multi, Types&&... args);
    Result::Multi add_handle(Handle&);

    std::pair<Result::Multi, int> perform();
    std::pair<Result::Multi, int> poll(int milliseconds);
    std::pair<Message,       int> get_info();

    bool is_invalid();
};

CURLMsg* Handles::Message::operator -> () {
    return this->p_message;
}

bool Handles::Message::is_valid() {
    return this->p_message != nullptr;
}

Handles::Handles(CURLM* handle) {
    this->handle = handle;
}

Handles::~Handles() {
    if (!this->is_invalid()) {
        Result::Multi result = curl_multi_cleanup(this->handle);

        this->handle = nullptr;

        if (result.is_invalid()) printf("%s [ ERROR: %s ]\n", "WARNING. IN DESTRUCTOR FAILED TO CLEANUP", result.get_name().data());
    }
}

Result::Multi Handles::destroy() {
    if (!this->is_invalid()) {
        Result::Multi result = curl_multi_cleanup(this->handle);

        this->handle = nullptr;

        if (result.is_invalid()) {
            printf("%s [ ERROR: %s ]\n", "WARNING. HANDLES: IN FUNCTION \"destroy\" FAILED TO CLEANUP", result.get_name().data());
            return result;
        }
    }

    return Result::Multi::NON_ERROR;
}

template<typename... Types>
Result::Multi Handles::set_option(Handle::Option::Multi option, Types&&... args) {
    Result::Multi result = curl_multi_setopt(this->handle, static_cast<CURLMoption>(option), args...);

    if (result.is_invalid()) {
        printf("%s [ ERROR: %s ]\n", "WARNING. HANDLES: IN FUNCTION \"set_option\" FAILED TO SET OPTION", result.get_name().data());
        return result;
    }

    return Result::Multi::NON_ERROR;
}

Result::Multi Handles::add_handle(Handle& handle) {
    Result::Multi result = curl_multi_add_handle(this->handle, handle);

    if (result.is_invalid()) {
        printf("%s [ ERROR: %s ]\n", "WARNING. HANDLES: IN FUNCTION \"add_handle\" FAILED TO ADD HANDLE", result.get_name().data());
        return result;
    }

    return Result::Multi::NON_ERROR;
}

std::pair<Result::Multi, int> Handles::perform() {
    std::pair<Result::Multi, int> output { Result::Multi::NON_ERROR, 0 };

    output.first = curl_multi_perform(this->handle, &output.second);

    if (output.first.is_invalid()) printf("%s [ ERROR: %s ]\n", "WARNING. HANDLES: IN FUNCTION \"perform\" FAILED TO PERFORM", output.first.get_name().data());

    return output;
}

std::pair<Result::Multi, int> Handles::poll(int milliseconds) {
    std::pair<Result::Multi, int> output { Result::Multi::NON_ERROR, 0 };

    output.first = curl_multi_poll(this->handle, nullptr, 0, milliseconds, &output.second);

    if (output.first.is_invalid()) printf("%s [ ERROR: %s ]\n", "WARNING. HANDLES: IN FUNCTION \"poll\" FAILED TO POLL", output.first.get_name().data());

    return output;
}

std::pair<Handles::Message, int> Handles::get_info() {
    std::pair<Handles::Message, int> output {};

    output.first.p_message = curl_multi_info_read(this->handle, &output.second);

    if (!output.first.is_valid()) printf("%s\n", "WARNING. HANDLES: IN FUNCTION \"get_info\" FAILED TO GET INFO");

    return output;
}

bool Handles::is_invalid() {
    return this->handle == nullptr;
}
