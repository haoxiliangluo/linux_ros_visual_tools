set(SOURCES
    main.cpp
    mainwindow.cpp
    system_panel.cpp
    process_panel.cpp
    resource_panel.cpp
    ros_panel.cpp
)

set(HEADERS
    mainwindow.h
    system_panel.h
    process_panel.h
    resource_panel.h
    ros_panel.h
)

qt5_wrap_cpp(MOC_SOURCES ${HEADERS})

add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${MOC_SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME}
    Qt5::Widgets
    Qt5::Concurrent
    Qt5::Network
    Qt5::Charts
)

if(ENABLE_ROS_INTEGRATION)
  target_link_libraries(${PROJECT_NAME} ${catkin_LIBRARIES})
  target_include_directories(${PROJECT_NAME} PRIVATE ${catkin_INCLUDE_DIRS})
endif()

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
