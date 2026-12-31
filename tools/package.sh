#!/bin/bash
# Package BBB 2002 decomp release tarball
# Usage: ./tools/package.sh

set -e

VERSION="rc0"
PACKAGE_NAME="bbb-2002-${VERSION}"
TARBALL="${PACKAGE_NAME}.tar.gz"

echo "Creating release package: ${TARBALL}"

# Create temp staging directory
STAGING=$(mktemp -d)
trap "rm -rf ${STAGING}" EXIT

# Create package structure
mkdir -p "${STAGING}/${PACKAGE_NAME}/src"
mkdir -p "${STAGING}/${PACKAGE_NAME}/tools"

# Copy source files
cp src/*.c src/*.h "${STAGING}/${PACKAGE_NAME}/src/"

# Copy tools (excluding compiled binaries)
for f in tools/*.py tools/*.c tools/*.json; do
    [ -f "$f" ] && cp "$f" "${STAGING}/${PACKAGE_NAME}/tools/"
done

# Copy root files
cp README.md "${STAGING}/${PACKAGE_NAME}/"
cp Makefile "${STAGING}/${PACKAGE_NAME}/"
cp Makefile.stub "${STAGING}/${PACKAGE_NAME}/"
cp CMakeLists.txt "${STAGING}/${PACKAGE_NAME}/"
cp Android.mk "${STAGING}/${PACKAGE_NAME}/"

# Create tarball
tar -czf "${TARBALL}" -C "${STAGING}" "${PACKAGE_NAME}"

# Report size
SIZE=$(stat -c%s "${TARBALL}" 2>/dev/null || stat -f%z "${TARBALL}")
echo ""
echo "Package created: ${TARBALL}"
echo "Size: ${SIZE} bytes ($(echo "scale=2; ${SIZE}/1024" | bc) KB)"

# List contents
echo ""
echo "Contents:"
tar -tzf "${TARBALL}" | head -30
echo "..."
TOTAL=$(tar -tzf "${TARBALL}" | wc -l)
echo "Total files: ${TOTAL}"
