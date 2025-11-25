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

# ${program_preprocessor} \
#     4> >("${program_data_structure_bin}" | ${program_wordcloud}) \
#     2> preprocessor.log

# ${program_preprocessor} \
#     4> >(
#         "${program_data_structure_bin}" 2> hmain.log | ${program_wordcloud} display.log
#     ) \
#     2> preprocessor.log


#### program_wordcloud outputs in the screen, that's bad
# ${program_preprocessor} \
#     4> >(
#         tee fd4.log \
#         | "${program_data_structure_bin}" 2> hmain.log \
#         | ${program_wordcloud} | display.log
#     ) \
#     2> preprocessor.log


#### better luck?
${program_preprocessor} \
    4> >(
        tee fd4.log \
        | "${program_data_structure_bin}" 2> hmain.log \
        | ${program_wordcloud}
    ) \
    2> preprocessor.log

# ${program_preprocessor} \
#     4> >(
#         tee fd4.log \
#         | "${program_data_structure_bin}" 2> hmain.log \
#         | tee hmain_stdout.log \
#         | ${program_wordcloud} display.log
#     ) \
#     2> preprocessor.log

# printing just hmain.out output
# ${program_preprocessor} \
#     4> >(
#         tee fd4.log \
#         | "${program_data_structure_bin}" 2> hmain.log 1> hmain_stdout.log \
#     ) \
#     2> preprocessor.log

# printing just hmain.out output 2

# ${program_preprocessor} \
#     4> >( tee fd4.log | "${program_data_structure_bin}" >hmain_stdout.log 2>hmain.log ) \
#     2> preprocessor.log