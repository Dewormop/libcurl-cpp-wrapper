#include <curl/curl.h>
#include <string_view>
#include <vector>
#include <utility>
#include <format>

#include "libraries/result_type/result_type.hpp"

namespace Curl {
    struct Error {
        enum class Easy;
        enum class Multi;
    };

    struct Option {
        enum class Easy;
        enum class Multi;
    };

    struct Logger {
        template<typename... Types>
        constexpr void info(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void warning(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void debug(std::string_view format, std::string_view parameters, Types&&...);
    };
};

#include "errors.hpp"
#include "options.hpp"
#include "logger.hpp"

namespace Curl {
    struct Result {
        using Easy = ResultType<Error::Easy, Error::Easy::NonError, CURLcode>;
        using Multi = ResultType<Error::Multi, Error::Multi::NonError, CURLMcode>;
    };
};

template<>
constexpr std::string_view Curl::Result::Easy::get_name() const {
    return curl_easy_strerror(this->value);
}

template<>
constexpr std::string_view Curl::Result::Multi::get_name() const {
    return curl_multi_strerror(this->value);
}

namespace Curl {
    Logger logger;

    struct LibraryInfo {
        struct InitializationFlags {
            using Value = long;
            enum : Value {
                All     = CURL_GLOBAL_ALL,
                SSL     = CURL_GLOBAL_SSL,
                Nothing = CURL_GLOBAL_NOTHING,
                Default = CURL_GLOBAL_DEFAULT
            };
        };

        bool is_initialized = false;

        Result::Easy initialize(InitializationFlags::Value flags) {
            Result::Easy result = curl_global_init(flags);
            if (result.is_invalid()) logger.warning("LIBRARY CURL : FAILED TO INITIALIZE", "ERROR: {}", result.get_name());
            else this->is_initialized = true;
            return result;
        }

        ~LibraryInfo() { this->cleanup(); }

        void cleanup() {
            if (this->is_initialized) {
                curl_global_cleanup();
                this->is_initialized = false;
            }
        }

        CURL*  get_handle()  { return curl_easy_init(); }
        CURLM* get_handles() { return curl_multi_init(); }
    };


    struct Handle {
        struct Easy {
            CURL* handle = nullptr;

            Easy(CURL* handle) : handle(handle) {}
            ~Easy() { this->destroy(); }

            void destroy();

            operator CURL* () { return this->handle; }

            template<typename... Types>
            Result::Easy set_option(Option::Easy, Types&&... args);

            void reset_options() { curl_easy_reset(this->handle); }

            Result::Easy perform();

            constexpr bool is_valid()   const { return !this->is_invalid(); }
            constexpr bool is_invalid() const { return this->handle == nullptr; }
        };

        struct Multi {
            struct Message {
                CURLMsg* p_message = nullptr;

                CURLMsg* operator -> () { return this->p_message; }

                constexpr bool is_valid()   const { return !this->is_invalid(); }
                constexpr bool is_invalid() const { return this->p_message == nullptr; }
            };

            CURLM* handle = nullptr;

            Multi(CURLM* handle) : handle(handle) {}
            ~Multi() { this->destroy(); }

            Result::Multi destroy();

            operator CURLM* () { return this->handle; }

            template<typename... Types>
            Result::Multi set_option(Option::Multi, Types&&... args);

            Result::Multi add_handle(Handle::Easy&);

            std::pair<Result::Multi, int> perform();
            std::pair<Result::Multi, int> poll(int milliseconds);
            std::pair<Message,       int> get_info();

            constexpr bool is_valid()   const { return !this->is_invalid(); }
            constexpr bool is_invalid() const { return this->handle == nullptr; }
        };
    };
};

#include "handle.hpp"
#include "handles.hpp"
