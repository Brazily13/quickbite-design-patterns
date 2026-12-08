#!/usr/bin/env bash
# Builds build/quickbite.jar: one runnable file that works on Java 8 or newer.
# Needs a JDK 9+ to build (for --release). Run it with:  java -jar build/quickbite.jar
set -euo pipefail
cd "$(dirname "$0")"

rm -rf build/classes
mkdir -p build/classes

javac --release 8 -Xlint:-options -d build/classes $(find src -name "*.java")
jar --create --file build/quickbite.jar --main-class com.quickbite.Main -C build/classes .

echo "Built build/quickbite.jar"
echo "Run it with: java -jar build/quickbite.jar"
