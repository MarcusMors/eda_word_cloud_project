#!/usr/bin/bash

# 1. Configuration
DEBUG=true

program_preprocessor="python3 ./preprocessor/preprocessor.py"
program_data_structure_file="./data_structure/hmain.cpp"
program_data_structure_bin="./data_structure/hmain.out"
program_wordcloud="python3 ./wordcloud/wordcloud_app.py"

# 2. Compilation
if [ "$DEBUG" = true ] ; then
    echo "Debug mode is ON"
    g++-14 -g3 ${program_data_structure_file} -fsanitize="address,undefined" -fno-omit-frame-pointer -Wall -o ${program_data_structure_bin}
else
    echo "Debug mode is OFF"
    g++-14 -O3 ${program_data_structure_file} -o ${program_data_structure_bin}
fi

echo ">> Starting Pipeline..."
echo ">> Preprocessor (Interface): Terminal"
echo ">> Data Structure:           Background (Logs: data_structure_STDERR.log)"
echo ">> Wordcloud App:            Background (Logs: wordcloud_stderr.log)"

# 3. The Execution Command
# PYTHONUNBUFFERED=1 ensures python output hits the logs immediately without waiting.
PYTHONUNBUFFERED=1 ${program_preprocessor} \
    2> preprocessor_STDERR.log \
    4> >( ${program_data_structure_bin} 2> data_structure_STDERR.log | ${program_wordcloud} > wordcloud_stdout.log 2> wordcloud_stderr.log )

echo ">> Pipeline finished."