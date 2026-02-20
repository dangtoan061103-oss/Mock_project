cmake_minimum_required(VERSION 3.16)
project(AutomotiveMusicPlayer VERSION 1.0)

# Bật xử lý tự động cho Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tìm các gói Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Multimedia Gui Quick Qml)

# Liệt kê file nguồn rõ ràng (Giúp Linker làm việc chính xác hơn)
file(GLOB_RECURSE SOURCES 
    "main.cpp"
    "backend/controller/*.cpp"
    "backend/model/src/*.cpp"
    "backend/model/include/*.hpp"
    "frontend/viewmodel/*.cpp"
    #"frontend/views/*.hpp"
)

add_executable(MusicPlayer ${SOURCES})

# Include thư mục chứa file .h của bạn
target_include_directories(MusicPlayer PRIVATE
    "${CMAKE_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/backend/controller"
    "${CMAKE_SOURCE_DIR}/backend/model/include"
    "${CMAKE_SOURCE_DIR}/frontend/viewmodel"
    #"${CMAKE_SOURCE_DIR}/backend/viewmodel"
)

# Liên kết thư viện Qt (Tự động xử lý đường dẫn include của Qt cho bạn)
target_link_libraries(MusicPlayer 
    PRIVATE 
    Qt6::Core 
    Qt6::Multimedia 
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
)