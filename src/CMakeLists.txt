# Create manager library - NEEDS TO INCLUDE REACHABILITY FILES
add_library(manager
    Manager.cpp
    Manager.h
    ManagerInterface.h
    Reachability.cpp        
    Reachability.h          
    ReachabilityInterface.h 
)

target_include_directories(manager PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Optional: main executable
add_executable(vdscp_main main.cpp)
target_link_libraries(vdscp_main manager)

# -------- bench and verify subdirectories --------
add_subdirectory(bench)
add_subdirectory(verify)
