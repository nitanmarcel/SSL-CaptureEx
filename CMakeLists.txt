cmake_minimum_required(VERSION 3.31)
project(sslcapture)

set(CMAKE_CXX_STANDARD 20)
list(PREPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

include(boost)
include(beast)
include(dobby)

find_package(OpenSSL REQUIRED)

add_executable(sslcapture main.cpp client.hpp sslhook.hpp processor.hpp)

target_link_libraries(sslcapture
        Boost::asio
        Boost::assert
        Boost::bind
        Boost::config
        Boost::container
        Boost::container_hash
        Boost::core
        Boost::endian
        Boost::intrusive
        Boost::logic
        Boost::mp11
        Boost::optional
        Boost::preprocessor
        Boost::smart_ptr
        Boost::static_assert
        Boost::static_string
        Boost::system
        Boost::throw_exception
        Boost::type_index
        Boost::type_traits
        Boost::winapi
        Boost::beast

        OpenSSL::SSL
        OpenSSL::Crypto
        dobby_static
)


