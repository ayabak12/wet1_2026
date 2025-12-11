# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-src"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-build"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/tmp"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/src/ds_tester-populate-stamp"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/src"
  "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/src/ds_tester-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/src/ds_tester-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/ayaba/CLionProjects/wet1/wet1_2026/cmake-build-debug/_deps/ds_tester-subbuild/ds_tester-populate-prefix/src/ds_tester-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
