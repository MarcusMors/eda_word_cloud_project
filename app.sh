#!/usr/bin/bash

DEBUG=true

program_preprocessor="python3 ./helper.py"
program_data_structure_file="helper.cpp"
program_data_structure_bin="./helper.out"
program_wordcloud="python3 ./helper2.py"

if [ "$DEBUG" = true ] ; then
    echo "Debug mode is ON"
    g++ -g ${program_data_structure_file} -o ${program_data_structure_bin}
else
    echo "Debug mode is OFF"
    g++ -O3 ${program_data_structure_file} -o ${program_data_structure_bin}
fi

# ${program_preprocessor} 3>&1 ${program_data_structure_bin} >&1 ${program_wordcloud}

# ${program_preprocessor} 4>&1 | "${program_data_structure_bin}" | ${program_wordcloud}

# ${program_preprocessor} 4

# ${program_preprocessor} 1>3

# exec "${program_data_structure_bin}" 0>$4
# exec "${program_data_structure_bin}" 1>

# ${program_preprocessor} 4>&0 "${program_data_structure_bin}" | ${program_wordcloud}

# ${program_preprocessor} 4>&0 | "${program_data_structure_bin}" | ${program_wordcloud}
# ${program_preprocessor} 1>&6
# ${program_preprocessor} 4>&2
# exec &6>&1 "${program_data_structure_bin}"
# ${program_preprocessor} 4>&6

# ${program_preprocessor} 4> "${program_data_structure_bin}" | ${program_wordcloud}
${program_preprocessor} 4> >("${program_data_structure_bin}" | ${program_wordcloud})

# ${program_preprocessor} 4> >("${program_data_structure_bin}") | ${program_wordcloud}
