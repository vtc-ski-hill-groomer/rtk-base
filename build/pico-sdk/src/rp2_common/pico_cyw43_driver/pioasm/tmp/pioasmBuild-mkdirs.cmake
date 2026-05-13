# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/home/amelia/pico/pico-sdk/tools/pioasm")
  file(MAKE_DIRECTORY "/home/amelia/pico/pico-sdk/tools/pioasm")
endif()
file(MAKE_DIRECTORY
  "/home/amelia/pico/rtk-base/build/pioasm"
  "/home/amelia/pico/rtk-base/build/pioasm-install"
  "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/tmp"
  "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
  "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src"
  "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/amelia/pico/rtk-base/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
