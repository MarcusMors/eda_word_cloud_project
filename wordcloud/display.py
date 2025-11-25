# Copyright (C) 2025 José Enrique Vilca Campana
# 
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU Affero General Public License as
# published by the Free Software Foundation, either version 3 of the
# License, or (at your option) any later version.
# 
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU Affero General Public License for more details.
# 
# You should have received a copy of the GNU Affero General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

import sys

# Open log file for writing
with open("app_helper2.log", "w") as log_file:
    # Read from stdin (which is stdout from helper.out)
    log_file.write("La wordcloud ha recibido:\n")
    log_file.write("-" * 40 + "\n")

    for line_number, line in enumerate(sys.stdin, 1):
        line = line.strip()
        log_file.write(f"Linea {line_number}: {line}\n")

    log_file.write("-" * 40 + "\n")
    log_file.write("helper2.py termino de procesar\n")