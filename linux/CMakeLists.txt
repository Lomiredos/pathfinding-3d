# Build Windows (MinGW) du projet depuis Linux, a lancer avec Wine (cf run.sh).
# Remplace SolutionGenerator.exe : memes projets et dependances que config/settings.json.
cmake_minimum_required(VERSION 3.20)
project(supernes-linux CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../src)
set(RES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../res)
set(THIRD_PARTY ${CMAKE_CURRENT_SOURCE_DIR}/third_party)

# Dependances telechargees une seule fois dans linux/third_party
function(fetch_archive name url sha256)
	if(EXISTS ${THIRD_PARTY}/${name})
		return()
	endif()
	set(archive ${THIRD_PARTY}/${name}.tar.gz)
	message(STATUS "Telechargement de ${name}")
	file(DOWNLOAD ${url} ${archive} EXPECTED_HASH SHA256=${sha256} STATUS status)
	list(GET status 0 code)
	if(NOT code EQUAL 0)
		file(REMOVE ${archive})
		message(FATAL_ERROR "Echec du telechargement de ${url} : ${status}")
	endif()
	file(ARCHIVE_EXTRACT INPUT ${archive} DESTINATION ${THIRD_PARTY})
	file(REMOVE ${archive})
endfunction()

fetch_archive(SDL3-3.4.16
	https://github.com/libsdl-org/SDL/releases/download/release-3.4.16/SDL3-devel-3.4.16-mingw.tar.gz
	c7ef65bd72eabac6e5b535411dbd8d5824d0aab24fd62ff8812666b336f18a9c)
fetch_archive(SDL3_ttf-3.2.2
	https://github.com/libsdl-org/SDL_ttf/releases/download/release-3.2.2/SDL3_ttf-devel-3.2.2-mingw.tar.gz
	bb57f26787d6a2e108158562feb061fcdf6f68a110f9c8cf9af42ff343d4e41c)
fetch_archive(DirectXMath-apr2025
	https://github.com/microsoft/DirectXMath/archive/refs/tags/apr2025.tar.gz
	8ac7f060d7fcc971d77c5a9f3ff98548ecf119c144a7c2dd9d21f4b66ba94cd4)

set(SDL3_ROOT ${THIRD_PARTY}/SDL3-3.4.16/x86_64-w64-mingw32)
set(SDL3_TTF_ROOT ${THIRD_PARTY}/SDL3_ttf-3.2.2/x86_64-w64-mingw32)

# MinGW ne fournit pas de lib d'import pour wmvcore (lecture MP3 du cpu-engine)
set(WMVCORE_LIB ${CMAKE_CURRENT_BINARY_DIR}/libwmvcore.a)
add_custom_command(OUTPUT ${WMVCORE_LIB}
	COMMAND x86_64-w64-mingw32-dlltool -d ${CMAKE_CURRENT_SOURCE_DIR}/wmvcore.def -l ${WMVCORE_LIB}
	DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/wmvcore.def)
add_custom_target(wmvcore-implib DEPENDS ${WMVCORE_LIB})

add_library(sdl3 INTERFACE)
target_include_directories(sdl3 INTERFACE
	${SDL3_ROOT}/include
	${SDL3_TTF_ROOT}/include
	${SDL3_TTF_ROOT}/include/SDL3_ttf)
target_link_libraries(sdl3 INTERFACE
	${SDL3_TTF_ROOT}/lib/libSDL3_ttf.dll.a
	${SDL3_ROOT}/lib/libSDL3.dll.a)

add_library(directxmath INTERFACE)
target_include_directories(directxmath INTERFACE ${THIRD_PARTY}/DirectXMath-apr2025/Inc)

# Un projet = un dossier de src/, comme avec SolutionGenerator
function(add_project name type)
	cmake_parse_arguments(P "PCH" "" "DEPS;LIBS" ${ARGN})
	file(GLOB sources CONFIGURE_DEPENDS ${SRC_DIR}/${name}/*.cpp)
	if(type STREQUAL "LIB")
		add_library(${name} STATIC ${sources})
	elseif(type STREQUAL "WINDOW")
		add_executable(${name} WIN32 ${sources})
	else()
		add_executable(${name} ${sources})
	endif()
	target_include_directories(${name} PUBLIC ${SRC_DIR}/${name})
	target_link_libraries(${name} PUBLIC ${P_DEPS} ${P_LIBS})
	if(P_PCH)
		target_precompile_headers(${name} PRIVATE ${SRC_DIR}/${name}/pch.h)
	endif()
	if(NOT type STREQUAL "LIB")
		target_link_options(${name} PRIVATE -static)
	endif()
endfunction()

# cpu-engine
add_project(cpu-core LIB PCH LIBS directxmath)
target_compile_options(cpu-core PUBLIC -msse4.1)
# _DEBUG active crtdbg (_CrtMemCheckpoint...) que MinGW ne fournit pas
target_compile_definitions(cpu-core PUBLIC NDEBUG)
add_dependencies(cpu-core wmvcore-implib)
target_link_libraries(cpu-core PUBLIC
	winmm ws2_32 xinput xaudio2_9 msacm32 ${WMVCORE_LIB} d2d1 ole32 gdi32 user32 uuid)
add_project(cpu-render LIB PCH DEPS cpu-core)
add_project(cpu-engine LIB PCH DEPS cpu-render)
add_project(Game WINDOW PCH DEPS cpu-engine)

# Projets SDL3
add_project(LightEngine LIB LIBS sdl3)
add_project(pf-core LIB)
add_project(pf-grid LIB DEPS pf-core)
add_project(Sample CONSOLE DEPS LightEngine pf-grid)

# Fichiers a cote des exe : DLL SDL et police de LightEngine
add_custom_command(TARGET Sample POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		${SDL3_ROOT}/bin/SDL3.dll ${SDL3_TTF_ROOT}/bin/SDL3_ttf.dll $<TARGET_FILE_DIR:Sample>
	COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
		${RES_DIR}/LightEngine/Fonts $<TARGET_FILE_DIR:Sample>/res/LightEngine/Fonts)
