#!/bin/bash

# CMake Learning Project - Clean All Build Directories
# This script removes all build directories

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "${BLUE}  CMake Learning Project - Clean All${NC}"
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

cleaned=0
skipped=0

# Clean each example
for example in "${examples[@]}"; do
    if [ -d "$example/build" ]; then
        echo -e "Cleaning ${YELLOW}$example${NC}/build..."
        rm -rf "$example/build"
        ((cleaned++))
    else
        echo -e "Skipping ${example} (no build directory)"
        ((skipped++))
    fi
done

echo ""
echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "${BLUE}  Clean Summary${NC}"
echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
echo -e "${GREEN}Cleaned: ${cleaned}${NC}"
echo -e "Skipped: ${skipped}"
echo ""
echo -e "${GREEN}✓ All build directories removed!${NC}"
echo ""
echo "To rebuild all examples, run:"
echo -e "  ${YELLOW}./build-all.sh${NC}"
echo ""
