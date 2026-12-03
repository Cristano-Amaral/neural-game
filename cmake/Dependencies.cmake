include(FetchContent)

# Always use the pinned release sources, never a globally installed package.
set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE NEVER)
set(SDL_SHARED OFF CACHE BOOL "Build SDL shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build SDL static library" FORCE)
set(SDL_GPU ON CACHE BOOL "Build SDL GPU API" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Build SDL test library" FORCE)
set(SDL_TESTS OFF CACHE BOOL "Build SDL tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Build SDL examples" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "Install SDL" FORCE)

set(GLM_BUILD_LIBRARY OFF CACHE BOOL "Use header-only GLM" FORCE)
set(GLM_BUILD_TESTS OFF CACHE BOOL "Build GLM upstream tests" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "Install GLM" FORCE)

FetchContent_Declare(SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.2/SDL3-3.4.2.tar.gz
    URL_HASH SHA256=ef39a2e3f9a8a78296c40da701967dd1b0d0d6e267e483863ce70f8a03b4050c
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_Declare(glm
    URL https://github.com/g-truc/glm/releases/download/1.0.2/glm-1.0.2.zip
    URL_HASH SHA256=77fff075c5ab0caf076fade41558c5458d9a242aba2b2076bb72008bdb51a35e
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(SDL3 glm)
