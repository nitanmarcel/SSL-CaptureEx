include(FetchContent)

set(BUILD_SHARED_LIBS OFF)

FetchContent_Declare(beast
        GIT_REPOSITORY "https://github.com/boostorg/beast"
        GIT_TAG "boost-1.88.0"
)

FetchContent_MakeAvailable(beast)