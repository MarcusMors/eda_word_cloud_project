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

import matplotlib.patches as patches
import matplotlib.pyplot as plt


def plot_circle_and_points():
    # Read data from file
    points = []
    circle_data = None
    
    with open("circle_data.txt") as f:
        for line in f:
            if line.startswith("CIRCLE"):
                circle_data = list(map(float, line.split()[1:]))
            else:
                x, y = map(float, line.split())
                points.append((x, y))

    # Create plot
    fig, ax = plt.subplots(figsize=(10, 10))
    ax.set_aspect('equal')

    # Plot points
    x_vals, y_vals = zip(*points)
    ax.scatter(x_vals, y_vals, c='blue', label='Points')

    # Plot circle if found
    if circle_data:
        cx, cy, radius = circle_data
        circle = patches.Circle((cx, cy), radius, 
                              fill=False, color='red', 
                              linewidth=2, label='Optimal Circle')
        ax.add_patch(circle)
        ax.plot(cx, cy, 'ro', markersize=5, label='Center')

    # Formatting
    plt.title("Point Distribution with Optimal Circle")
    plt.xlabel("X")
    plt.ylabel("Y")
    plt.grid(True)
    plt.legend()
    plt.xlim(0, 100)
    plt.ylim(0, 100)
    # plt.()
    plt.show()

if __name__ == "__main__":
    plot_circle_and_points()