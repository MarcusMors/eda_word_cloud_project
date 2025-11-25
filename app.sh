#!/usr/bin/bash

DEBUG=false

program_preprocessor="python3 ./preprocessor/preprocessor.py"
# program_data_structure_file="./data_structure/data_structure.cpp"
program_data_structure_file="./data_structure/hmain.cpp"
# program_data_structure_bin="./data_structure/data_structure.out"
program_data_structure_bin="./data_structure/hmain.out"
program_wordcloud="python3 ./wordcloud/display2.py"

if [ "$DEBUG" = true ] ; then
    echo "Debug mode is ON"
    g++ -g ${program_data_structure_file} -o ${program_data_structure_bin}
else
    echo "Debug mode is OFF"
    g++ -O3 ${program_data_structure_file} -o ${program_data_structure_bin}
fi

${program_preprocessor} \
    4> >("${program_data_structure_bin}" | ${program_wordcloud}) \
    2> preprocessor.log