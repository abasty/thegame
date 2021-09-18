#!/bin/bash
# $1 is input directory where *.voice files are
# $2 is output directory

compile()
{
    PREFIX=${OUT_DIR}/${1%%.voice}
    read ESPEAK ESPEAK_OPTIONS
    while read ID STRING; do
#		echo "${ESPEAK} ${ESPEAK_OPTIONS} -w ${PREFIX}-${ID}.wav '${STRING}'"
        if [ -n "$ID" -a -n "STRING" ]; then
            ${ESPEAK} ${ESPEAK_OPTIONS} -w "${PREFIX}-${ID}.wav" "${STRING}"
        fi
    done
}

if [ -n "$2" ]; then
    mkdir -p "$2"
    OUT_DIR=$2
else
    OUT_DIR=.
fi

for FILE in $1/*.voice
do
    if [ -f "$FILE" ]; then
        echo "Creating voices from $FILE"
        compile ${FILE##$1} <"$FILE"
    fi
done
