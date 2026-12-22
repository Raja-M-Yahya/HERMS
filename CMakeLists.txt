cmake_minimum_required(VERSION 3.20)
project(HospitalEmergencyResourceManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hospital_model
    src/HospitalException.cpp
    src/Validator.cpp
    src/BillItem.cpp
    src/Bill.cpp
    src/Person.cpp
    src/Patient.cpp
    src/Doctor.cpp
    src/TimeSlot.cpp
    src/Appointment.cpp
    src/Resource.cpp
    src/Bed.cpp
    src/Equipment.cpp
    src/EmergencyDepartment.cpp)
target_include_directories(hospital_model PUBLIC include)

find_package(SFML 2.5 COMPONENTS graphics window system)
if(SFML_FOUND)
    add_executable(hospital_app
        src/main.cpp
        src/HospitalApp.cpp
        src/Screen.cpp
        src/DashboardScreen.cpp
        src/PatientScreen.cpp
        src/ResourceScreen.cpp
        src/DoctorScreen.cpp
        src/BillingScreen.cpp
        src/Button.cpp
        src/TextBox.cpp
        src/StatusBar.cpp)
    target_link_libraries(hospital_app PRIVATE hospital_model sfml-graphics sfml-window sfml-system)
    add_custom_command(TARGET hospital_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:hospital_app>/assets)
else()
    message(WARNING "SFML 2.5 or later was not found. Only the model library and tests will be built.")
endif()

enable_testing()
add_executable(hospital_tests tests/hospital_tests.cpp)
target_link_libraries(hospital_tests PRIVATE hospital_model)
add_test(NAME hospital_model_tests COMMAND hospital_tests)
