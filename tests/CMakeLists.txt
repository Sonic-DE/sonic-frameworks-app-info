include(ECMMarkAsTest)

find_package(Qt6 ${REQUIRED_QT_VERSION} CONFIG REQUIRED Test)

macro(kservice_executable_tests)
  foreach(_testname ${ARGN})
    add_executable(${_testname} ${_testname}.cpp sonic_logging_component.cpp)
    target_link_libraries(${_testname} KF6::Service Sonic::Logging)
    ecm_mark_as_test(${_testname})
  endforeach(_testname)
endmacro()

kservice_executable_tests(
  kservicegroup_dumper
  findservice
  ktraderclient
  findintent
)

add_executable(kmimeassociations_dumper)
ecm_mark_as_test(kmimeassociations_dumper)

target_sources(kmimeassociations_dumper PRIVATE
    kmimeassociations_dumper.cpp
    ../src/sycoca/kmimeassociations.cpp
    sonic_logging_component.cpp
)

target_link_libraries(kmimeassociations_dumper KF6::Service KF6::CoreAddons KF6::ConfigCore Sonic::Logging)
