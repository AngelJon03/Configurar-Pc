#!/bin/bash
set -eu
: "${TOOLS:?Android build tools}" "${ANDROID_JAR:?platform android.jar}" "${KEYSTORE:?Signing keystore}"
KOTLIN_LIB=$(dirname "$(realpath "$(command -v kotlinc)")")/../lib
kotlinc android/Main.kt -no-reflect -classpath "$ANDROID_JAR" -d dist/app.jar
"$TOOLS/d8" --release --min-api 26 --lib "$ANDROID_JAR" --output dist dist/app.jar "$KOTLIN_LIB/kotlin-stdlib.jar"
"$TOOLS/aapt2" link -I "$ANDROID_JAR" --manifest android/AndroidManifest.xml -A dist/assets -o dist/base.apk
(cd dist && zip -q base.apk classes.dex)
"$TOOLS/zipalign" -f 4 dist/base.apk dist/aligned.apk
"$TOOLS/apksigner" sign --ks "$KEYSTORE" --ks-pass env:RIG_PASS --out dist/RigLab.apk dist/aligned.apk
"$TOOLS/apksigner" verify --verbose dist/RigLab.apk
