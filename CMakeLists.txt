cmake_minimum_required(VERSION 3.16)
project(ga_life LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Если тип сборки не задан, собираем оптимизированную версию.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Движок клеточного автомата.
add_library(life_engine src/life/LifeEngine.cpp)
target_include_directories(life_engine PUBLIC include)

# Функция выживаемости для задачи "Жизнь".
add_library(life_survival src/ga/LifeSurvival.cpp)
target_include_directories(life_survival PUBLIC include)
target_link_libraries(life_survival PUBLIC life_engine)

# Операции варианта 3 и головной цикл ГА.
add_library(ga_core
    src/ga/RandomSelection.cpp
    src/ga/OnePointCrossover.cpp
    src/ga/TailReverseMutation.cpp
    src/ga/GeneticAlgorithm.cpp
)
target_include_directories(ga_core PUBLIC include)
target_link_libraries(ga_core PUBLIC life_survival)

# Программа одного запуска алгоритма.
add_executable(ga_life src/main.cpp)
target_link_libraries(ga_life PRIVATE ga_core)

# Пошаговый визуализатор.
add_executable(life_vis src/visualize.cpp)
target_link_libraries(life_vis PRIVATE life_engine)

# Проверки движка, оценки и генетического алгоритма.
add_executable(test_life tests/test_life.cpp)
target_link_libraries(test_life PRIVATE life_engine)

add_executable(test_survival tests/test_survival.cpp)
target_link_libraries(test_survival PRIVATE life_survival)

add_executable(test_ga tests/test_ga.cpp)
target_link_libraries(test_ga PRIVATE ga_core)

enable_testing()
add_test(NAME life_engine COMMAND test_life)
add_test(NAME life_survival COMMAND test_survival)
add_test(NAME ga_core COMMAND test_ga)
