cmake_minimum_required(VERSION 3.10.2)
project(yapb CXX)

# YaPB bot (loaded with the "-yapb" launch option)
#   Windows : cstrike/addons/yapb/dlls/yapb.dll
#   Linux   : cstrike/addons/yapb/dlls/yapb.so
#   Android : libyapb.so (packed into the APK, loads libserver.so from XASH3D_GAMELIBDIR)

set(YAPB_SRCS
	source/basecode.cpp
	source/chatlib.cpp
	source/combat.cpp
	source/engine.cpp
	source/globals.cpp
	source/interface.cpp
	source/manager.cpp
	source/navigate.cpp
	source/support.cpp
	source/waypoint.cpp
)

if(WIN32)
	list(APPEND YAPB_SRCS project/yapb.rc)
endif()

add_library(yapb SHARED ${YAPB_SRCS})

target_include_directories(yapb PRIVATE
	include
	include/engine
)

# YaPB is written for C++11/14, do not inherit the project wide C++17
set_target_properties(yapb PROPERTIES
	CXX_STANDARD 14
	CXX_STANDARD_REQUIRED ON
	CXX_EXTENSIONS ON
)

if(MSVC)
	target_compile_definitions(yapb PRIVATE
		WIN32
		_CRT_SECURE_NO_WARNINGS
		_CRT_NONSTDC_NO_DEPRECATE
	)
	target_link_libraries(yapb PRIVATE ws2_32.lib)
elseif(NOT WIN32)
	# Linux / Android
	target_compile_definitions(yapb PRIVATE LINUX _LINUX POSIX)
	target_compile_options(yapb PRIVATE
		-fno-strict-aliasing
		-fno-exceptions
		-fno-rtti
		-fvisibility=default
		-Wno-write-strings
		-Wno-narrowing
		-Wno-deprecated-declarations
	)
	if(CMAKE_COMPILER_IS_GNUCXX)
		target_compile_options(yapb PRIVATE -fpermissive)
	endif()
	target_link_libraries(yapb PRIVATE ${CMAKE_DL_LIBS})
	if(ANDROID)
		target_link_libraries(yapb PRIVATE log)
	endif()
endif()

if(ANDROID OR IOS)
	# keep the "lib" prefix: libyapb.so (the engine loads it through "-yapb")
	set_target_properties(yapb PROPERTIES OUTPUT_NAME "yapb")
else()
	set_target_properties(yapb PROPERTIES
		PREFIX ""
		OUTPUT_NAME "yapb"
	)
	install(TARGETS yapb DESTINATION "${CMAKE_INSTALL_PREFIX}/cstrike/addons/yapb/dlls")
endif()
