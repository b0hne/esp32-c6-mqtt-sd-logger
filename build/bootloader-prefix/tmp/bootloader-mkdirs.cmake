# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/b0hne/.espressif/v5.5.2/esp-idf/components/bootloader/subproject"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/tmp"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/src/bootloader-stamp"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/src"
  "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/b0hne/ESP-IDF/ESP32-C6-LCD-1.47-Test/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
