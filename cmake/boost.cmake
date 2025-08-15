include(FetchContent)

set(BUILD_SHARED_LIBS OFF)

set(BOOST_INCLUDE_LIBRARIES
        asio
        assert
        bind
        config
        container
        container_hash
        core
        endian
        intrusive
        logic
        mp11
        optional
        preprocessor
        smart_ptr
        static_assert
        static_string
        system
        throw_exception
        type_index
        type_traits
        winapi

        thread
        chrono
        date_time
        filesystem
        url
        http_proto
)

FetchContent_Declare(
        boost
        URL "https://github.com/boostorg/boost/releases/download/boost-1.88.0/boost-1.88.0-cmake.tar.gz"
        URL_HASH SHA256=dcea50f40ba1ecfc448fdf886c0165cf3e525fef2c9e3e080b9804e8117b9694
        DOWNLOAD_EXTRACT_TIMESTAMP true
)

FetchContent_MakeAvailable(boost)