cmake_minimum_required(VERSION 3.19)

project(BreakBuddy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

qt_add_executable(BreakBuddy
    WIN32 MACOSX_BUNDLE

    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    registrationwindow.h
    registrationwindow.cpp
    registrationwindow.ui

    backend/User.h
    backend/User.cpp

    backend/Student.h
    backend/Student.cpp

    backend/BreakSlot.h
    backend/BreakSlot.cpp

    backend/Match.h

    backend/StudentMatcher.h
    backend/StudentMatcher.cpp

    backend/StudentRecord.h
    backend/StudentRecord.cpp

    dashboardwindow.h
    dashboardwindow.cpp
    dashboardwindow.ui

    profilewindow.h
    profilewindow.cpp
    profilewindow.ui

    backend/availabilitywindow.h
    backend/availabilitywindow.cpp
    backend/availabilitywindow.ui

    backend/findbuddywindow.h
    backend/findbuddywindow.cpp
    backend/findbuddywindow.ui

    hostwindow.h
    hostwindow.cpp
    hostwindow.ui

    backend/joinedbreakwindow.h
    backend/joinedbreakwindow.cpp
    backend/joinedbreakwindow.ui

    participantswindow.h
    participantswindow.cpp
    participantswindow.ui
    databasemanager.h databasemanager.cpp
)

target_include_directories(BreakBuddy PRIVATE backend)

target_link_libraries(BreakBuddy
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
)

install(TARGETS BreakBuddy
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BreakBuddy
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})