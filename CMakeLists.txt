cmake_minimum_required(VERSION 3.20)

project(Parkour LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/*.c"
    "${CMAKE_SOURCE_DIR}/engine/*.cpp"
    "${CMAKE_SOURCE_DIR}/engine/*.c"
    "${CMAKE_SOURCE_DIR}/third_party/*.c"
    "${CMAKE_SOURCE_DIR}/third_party/*.cpp"
)

add_executable(Parkour
	${SOURCES}
)

set_target_properties(Parkour PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

target_compile_options(Parkour PRIVATE /EHsc)

target_include_directories(Parkour PRIVATE
	"${CMAKE_SOURCE_DIR}/third_party/include/glm/"
	"${CMAKE_SOURCE_DIR}/third_party/include/glad/"
	"${CMAKE_SOURCE_DIR}/third_party/include/assimp/"
	"${CMAKE_SOURCE_DIR}/third_party/include/glfw-3.5.1/"
	"${CMAKE_SOURCE_DIR}/third_party/include/nlohmann/"
	"${CMAKE_SOURCE_DIR}/third_party/include/stbi/"
	"${CMAKE_SOURCE_DIR}/third_party/include/"
	${CMAKE_SOURCE_DIR}
)

target_link_libraries(Parkour PRIVATE 
	${CMAKE_SOURCE_DIR}/third_party/libs/glfw3.lib
	${CMAKE_SOURCE_DIR}/third_party/libs/assimp-vc143-mtd.lib
   opengl32
)
