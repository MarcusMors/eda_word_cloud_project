#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

using namespace std;

struct point
{
  double x, y;
  point(double x = 0, double y = 0) : x(x), y(y) {}
};

struct circle
{
  point center;
  double radius;
  circle(point c = point(), double r = 0) : center(c), radius(r) {}
};

double distance_squared(const point &a, const point &b)
{
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  return dx * dx + dy * dy;
}

bool is_inside(const point &p, const circle &c) { return distance_squared(p, c.center) <= c.radius * c.radius + 1e-9; }

circle circle_from_three_points(const point &a, const point &b, const point &c)
{
  double A = b.x - a.x;
  double B = b.y - a.y;
  double C = c.x - a.x;
  double D = c.y - a.y;
  double E = A * (a.x + b.x) + B * (a.y + b.y);
  double F = C * (a.x + c.x) + D * (a.y + c.y);
  double G = 2 * (A * (c.y - b.y) - B * (c.x - b.x));

  if (abs(G) < 1e-9) { return circle(point(), numeric_limits<double>::infinity()); }

  point center((D * E - B * F) / G, (A * F - C * E) / G);
  double radius = sqrt(distance_squared(center, a));
  return circle(center, radius);
}

circle find_bisecting_circle(const vector<point> &points)
{
  int n = points.size();
  if (n == 0) { return circle(); }

  circle best_circle;
  int best_diff = numeric_limits<int>::max();

  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      for (int k = j + 1; k < n; ++k) {
        circle current_circle = circle_from_three_points(points[i], points[j], points[k]);
        int inside_count = 0;

        for (const point &p : points) {
          if (is_inside(p, current_circle)) { inside_count++; }
        }

        int current_diff = abs(2 * inside_count - n);
        if (current_diff < best_diff) {
          best_diff = current_diff;
          best_circle = current_circle;
          if (best_diff == 0) { return best_circle; }
        }
      }
    }
  }

  for (int i = 0; i < n; ++i) {
    vector<double> distances;
    for (const point &p : points) { distances.push_back(distance_squared(p, points[i])); }
    sort(distances.begin(), distances.end());
    double median_dist = distances[n / 2];
    circle current_circle(points[i], sqrt(median_dist));
    int inside_count = 0;

    for (const point &p : points) {
      if (is_inside(p, current_circle)) { inside_count++; }
    }

    int current_diff = abs(2 * inside_count - n);
    if (current_diff < best_diff) {
      best_diff = current_diff;
      best_circle = current_circle;
      if (best_diff == 0) { return best_circle; }
    }
  }

  return best_circle;
}

int main()
{
  vector<point> points;
  random_device rd;
  mt19937 gen(rd());
  uniform_real_distribution<double> dist(0.0, 100.0);

  for (int i = 0; i < 100; ++i) { points.emplace_back(dist(gen), dist(gen)); }

  circle bisecting_circle = find_bisecting_circle(points);

  int inside_count = 0;
  for (const point &p : points) {
    if (is_inside(p, bisecting_circle)) { inside_count++; }
  }

  cout << "Bisecting Circle Results:\n";
  cout << "Center: (" << bisecting_circle.center.x << ", " << bisecting_circle.center.y << ")\n";
  cout << "Radius: " << bisecting_circle.radius << "\n";
  cout << "Points inside: " << inside_count << "/100\n";
  cout << "Split difference: " << abs(100 - 2 * inside_count) << "\n";

  return 0;
}