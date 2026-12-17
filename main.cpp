#include "curl.hpp"
int main() {
    Curl::LibraryInfo l;

    l.initialize(Curl::LibraryInfo::InitializationFlags::Default);

    Curl::Handle::Easy h = l.get_handle();

    h.set_option(Curl::Option::Easy::Url, "www.google.com");

    Curl::Handle::Multi H = l.get_handles();

    H.add_handle(h);

    while (true) { H.perform();}

    l.cleanup();
}
