#-------------------------------------------------------------------------------
# Project: Recruitment
# File: Rotation/CMakeLists.txt
#
# Copyright (C) 2018 Nintendo, All rights reserved.
#
# These coded instructions, statements, and computer programs contain proprietary
# information of Nintendo and/or its licensed developers and are protected by
# national and international copyright laws. They may not be disclosed to third
# parties or copied or duplicated in any form, in whole or in part, without the
# prior written consent of Nintendo.
#
# The content herein is highly confidential and should be handled accordingly.
#-------------------------------------------------------------------------------

include(../helpers.cmake)

set(SRC_FILES
	"main.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/all.h"
)

set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/all.h" PROPERTIES GENERATED TRUE)

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/check.cpp")
	list(APPEND SRC_FILES "check.cpp")
	add_definitions("-DHAVE_CHECK")
endif()

source_group("Source Files" FILES ${SRC_FILES})

build_src_files_list(${CMAKE_CURRENT_SOURCE_DIR} TRUE)

set(DATA_FILES
	"Data/Philips PM5564_512.png"
	"Data/Philips PM5564_8192.png"
)
source_group("Data" FILES ${DATA_FILES})

add_executable(Rotation
	${SRC_FILES}
	${DATA_FILES}
)

target_link_libraries(Rotation PRIVATE Helpers)

set(SUBMISSION_FILES "${SUBMISSION_FILES}" PARENT_SCOPE)
