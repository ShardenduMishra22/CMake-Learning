#!/bin/bash

# CMake Learning Project - Build All Examples
# This script builds all 11 examples in sequence
#
# Usage: ./build-all.sh [--verbose]
#        --verbose : Show full build output

# Don't exit on error - we want to try all examples
# set -e

# Check for verbose flag
VERBOSE=0
if [ "$1" = "--verbose" ] || [ "$1" = "-v" ]; then
    VERBOSE=1
fi

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "${BLUE}  CMake Learning Project - Build All Examples${NC}"
echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo ""

# Array of example directories
examples=(
    "01-hello-world"
    "02-multiple-files"
    "03-headers-and-libraries"
    "04-static-library"
    "05-shared-library"
    "06-subdirectories"
    "07-finding-packages"
    "08-custom-commands"
    "09-testing"
    "10-install-and-package"
    "11-advanced-features"
)

# Counter for success/failure
total=${#examples[@]}
success=0
failed=0

# Build each example
for example in "${examples[@]}"; do
    echo -e "${YELLOW}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${NC}"
    echo -e "${YELLOW}Building: ${example}${NC}"
    echo -e "${YELLOW}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${NC}"
    
    if [ ! -d "$example" ]; then
        echo -e "${RED}✗ Directory not found: $example${NC}"
        ((failed++))
        continue
    fi
    
    cd "$example"
    
    # Clean previous build
    if [ -d "build" ]; then
        echo "Cleaning previous build..."
        rm -rf build
    fi
    
    # Create build directory
    mkdir build
    cd build
    
    # Configure
    echo "Configuring..."
    if [ $VERBOSE -eq 1 ]; then
        cmake ..
        config_result=$?
    else
        cmake .. > /dev/null 2>&1
        config_result=$?
    fi
    
    if [ $config_result -eq 0 ]; then
        echo -e "${GREEN}✓ Configure successful${NC}"
    else
        echo -e "${RED}✗ Configure failed${NC}"
        if [ $VERBOSE -eq 0 ]; then
            echo -e "${YELLOW}  (run with --verbose to see error details)${NC}"
        fi
        cd ../..
        ((failed++))
        continue
    fi
    
    # Build
    echo "Building..."
    if [ $VERBOSE -eq 1 ]; then
        cmake --build .
        build_result=$?
    else
        cmake --build . > /dev/null 2>&1
        build_result=$?
    fi
    
    if [ $build_result -eq 0 ]; then
        echo -e "${GREEN}✓ Build successful${NC}"
        ((success++))
    else
        echo -e "${RED}✗ Build failed${NC}"
        if [ $VERBOSE -eq 0 ]; then
            echo -e "${YELLOW}  (run with --verbose to see error details)${NC}"
        fi
        cd ../..
        ((failed++))
        continue
    fi
    
    # Return to root
    cd ../..
    echo ""
done

# Summary
echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "${BLUE}  Build Summary${NC}"
echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "Total examples:    ${total}"
echo -e "${GREEN}Successful builds: ${success}${NC}"
if [ $failed -gt 0 ]; then
    echo -e "${RED}Failed builds:     ${failed}${NC}"
else
    echo -e "Failed builds:     0"
fi
echo ""

if [ $success -eq $total ]; then
    echo -e "${GREEN}🎉 All examples built successfully!${NC}"
    echo ""
    echo "You can now run any example:"
    echo "  cd 01-hello-world/build && ./hello_world"
    echo "  cd 04-static-library/build && ./calculator"
    echo "  cd 09-testing/build && ctest"
    echo ""
    exit 0
else
    echo -e "${YELLOW}⚠ Some examples failed to build${NC}"
    echo ""
    echo "To see detailed error messages, run:"
    echo -e "  ${YELLOW}./build-all.sh --verbose${NC}"
    echo ""
    exit 1
fi
