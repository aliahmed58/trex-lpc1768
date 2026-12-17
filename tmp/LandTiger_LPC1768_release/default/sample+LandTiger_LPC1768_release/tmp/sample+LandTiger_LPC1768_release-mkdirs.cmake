# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release")
  file(MAKE_DIRECTORY "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release")
endif()
file(MAKE_DIRECTORY
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/1"
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release"
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/tmp"
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/src/sample+LandTiger_LPC1768_release-stamp"
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/src"
  "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/src/sample+LandTiger_LPC1768_release-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/src/sample+LandTiger_LPC1768_release-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/ali/polito/comp-arch/extrapoints/trex-lpc1768/tmp/LandTiger_LPC1768_release/default/sample+LandTiger_LPC1768_release/src/sample+LandTiger_LPC1768_release-stamp${cfgdir}") # cfgdir has leading slash
endif()
