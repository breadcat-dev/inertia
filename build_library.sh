set -e

BUILD_PATH=external/build
INCLUDE_PATH=external/include
LIBRARY_PATH=external/lib
SOURCE_PATH=external/src

mkdir -p "$BUILD_PATH" "$LIBRARY_PATH"

mapfile -t SOURCES < <(find "$SOURCE_PATH/$1" -type f)
mapfile -t INCLUDES < <(find "$INCLUDE_PATH/$1" -type d)

for file in "${SOURCES[@]}"; do
    object="$BUILD_PATH/${file#"$SOURCE_PATH/$1/"}"
    object="${object%.cpp}.o"

    mkdir -p "$(dirname "$object")"

    clang++ -std=c++23 -O3 "${INCLUDES[@]/#/-I}" -c "$file" -o "$object"
done

ar rcs "$LIBRARY_PATH/lib$1.a" "$BUILD_PATH"/*.o
rm -rf "$BUILD_PATH"