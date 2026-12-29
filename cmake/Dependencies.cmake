include_guard(GLOBAL)

include(FetchContent)

# ---------------------------------------------------------------------------
# Third-party Dependencies
# ---------------------------------------------------------------------------

# fmt
add_library(TradingFmt INTERFACE)

target_include_directories(TradingFmt
    SYSTEM INTERFACE
        "${THIRD_PARTY_DIR}/fmt/include"
)

# spdlog
add_library(TradingSpdlog INTERFACE)

target_include_directories(TradingSpdlog
    SYSTEM INTERFACE
        "${THIRD_PARTY_DIR}/spdlog/include"
)

target_link_libraries(TradingSpdlog
    INTERFACE
        TradingFmt
)

# nlohmann/json
add_library(TradingJson INTERFACE)

target_include_directories(TradingJson
    SYSTEM INTERFACE
        "${THIRD_PARTY_DIR}/json/include"
)

# ---------------------------------------------------------------------------
# Boost
# ---------------------------------------------------------------------------

message(STATUS "[dependency] finding Boost")

cmake_policy(SET CMP0167 NEW)

find_package(Boost 1.86 QUIET COMPONENTS
    asio
    beast
    json
)

if(NOT Boost_FOUND)
    message(STATUS "[dependency] Boost not found, fetching from GitHub")

    set(BOOST_INCLUDE_LIBRARIES asio beast json)
    set(BOOST_ENABLE_CMAKE ON)

    FetchContent_Declare(boost
            GIT_REPOSITORY https://github.com/boostorg/boost.git
            GIT_TAG boost-1.86.0
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
            GIT_SUBMODULES_RECURSE TRUE
            SYSTEM
    )

    FetchContent_MakeAvailable(boost)

else()
    message(STATUS "[dependency] using system Boost ${Boost_VERSION}")
endif()

# ---------------------------------------------------------------------------
# Boost Target
# ---------------------------------------------------------------------------

add_library(TradingBoost INTERFACE)

target_link_libraries(TradingBoost
    INTERFACE
        Boost::headers
        Boost::asio
        Boost::beast
        Boost::json
)
