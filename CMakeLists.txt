# 최신 CMake 버전을 요구하도록 설정 (C++23 표준 및 모던 기능 지원)
cmake_minimum_required(VERSION 3.25)

# CMP0141 정책: MSVC 컴파일러 디버그 정보 형식(Hot Reload / EditAndContinue) 지원
if(POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# 프로젝트 이름 및 C++ 언어 명시
project("CMC Server Engine"
  VERSION 0.1.0
  LANGUAGES CXX
)

# 전역 C++23 표준 설정
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON) # C++23을 지원하지 않는 컴파일러일 경우 빌드 에러 발생
set(CMAKE_CXX_EXTENSIONS OFF)       # 컴파일러 독자 확장 기능 비활성화 (순수 C++23 이식성 확보)

# 1. asio / nlohmann_json 패키지 찾기
find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

# 2. src 폴더 안의 모든 .cpp 파일 자동으로 긁어오기
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 3. 실행 파일 생성 (반드시 target_* 명령어보다 위에 있어야 함!)
add_executable(CMC_Server_Engine ${SOURCES} "src/Common.h" "src/Network/Session/Session.cpp" "src/Network/Packet/PacketReader.cpp" "src/NBT/NbtWriter.cpp" "src/Network/Protocol/Factory/UpdateTagsBuilder.cpp" "src/Entity/Player/Player.cpp" "src/World/World.cpp" "src/Entity/Entity.cpp" "src/Network/Handlers/HandshakeHandler.cpp" "src/Network/Handlers/StatusHandler.cpp" "src/Network/Handlers/LoginHandler.cpp" "src/Network/Handlers/ConfigHandler.cpp" "src/Network/Handlers/PlayHandler.cpp" "src/Network/Handlers/PacketDispatcher/PacketDispatcher.cpp" "src/Network/Protocol/Factory/PacketFactory.cpp" "src/FileSystem/FileIo.cpp" "src/FileSystem/FileJson.cpp" "src/Core/Server.cpp" "src/Logger/Logger.cpp" "src/World/Chunk/Chunk.cpp"  "src/World/WorldManager/WorldManager.cpp" "src/Network/Handlers/PlayHandler/PositionRotation.cpp" "src/Network/Handlers/PlayHandler/PlayerAbilities.cpp" "src/Block/BlockRegistry.cpp" "src/Block/BlockLoader.cpp" "src/Item/ItemRegistry.cpp" "src/Item/ItemLoader.cpp" "src/Config/ServerConfigLoader.cpp" "src/Console/ServerConsole.cpp" "src/Console/ConsoleManager.cpp" "src/World/Chunk/ChunkManager/ChunkManager.cpp" "src/World/Chunk/ChunkGenerator/ChunkGenerator.cpp" "src/World/Chunk/ChunkViewManager/ChunkViewManager.cpp")

# 4. 인클루드 경로 추가 (PRIVATE 키워드 사용, 따옴표로 공백 감싸기)
target_include_directories(CMC_Server_Engine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# 5. asio 타겟 연결
target_link_libraries(CMC_Server_Engine PRIVATE
    nlohmann_json::nlohmann_json
    asio::asio
)