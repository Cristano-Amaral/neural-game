if(NOT DEFINED CLIENT_EXECUTABLE OR NOT EXISTS "${CLIENT_EXECUTABLE}")
    message(FATAL_ERROR "game_client executable not found: ${CLIENT_EXECUTABLE}")
endif()

execute_process(
    COMMAND "${CLIENT_EXECUTABLE}" --smoke
    RESULT_VARIABLE client_result
    OUTPUT_VARIABLE client_output
    ERROR_VARIABLE client_error
    TIMEOUT 5
)
if(NOT "${client_result}" STREQUAL "0")
    message(FATAL_ERROR "game_client failed (${client_result}): ${client_error}")
endif()

string(REPLACE "\r\n" "\n" client_output "${client_output}")
if(NOT "${client_output}" STREQUAL "Neural Game: inicializacao M0.1.\n")
    message(FATAL_ERROR "Unexpected game_client output: [${client_output}]")
endif()
message(STATUS "game_client: expected output, exit 0, completed within 5 seconds")
