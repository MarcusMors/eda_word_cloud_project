#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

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

  if (std::abs(G) < 1e-9) { return circle(point(), std::numeric_limits<double>::infinity()); }

  point center((D * E - B * F) / G, (A * F - C * E) / G);
  return circle(center, std::sqrt(distance_squared(center, a)));
}

circle circle_from_two_points(const point &a, const point &b)
{
  point center((a.x + b.x) / 2, (a.y + b.y) / 2);
  return circle(center, std::sqrt(distance_squared(a, b)) / 2);
}

point compute_centroid(const std::vector<point> &points)
{
  point centroid;
  for (const auto &p : points) {
    centroid.x += p.x;
    centroid.y += p.y;
  }
  centroid.x /= points.size();
  centroid.y /= points.size();
  return centroid;
}

circle find_most_desirable_circle(const std::vector<point> &points)
{
  const int n = points.size();
  circle best_circle;
  int best_diff = std::numeric_limits<int>::max();
  double best_compactness = std::numeric_limits<double>::max();

  auto evaluate_circle = [&](const circle &c) {
    int inside_count = 0;
    for (const auto &p : points) {
      if (is_inside(p, c)) inside_count++;
    }

    const int current_diff = std::abs(2 * inside_count - n);
    const double compactness = c.radius;

    if (current_diff < best_diff || (current_diff == best_diff && compactness < best_compactness)) {
      best_diff = current_diff;
      best_compactness = compactness;
      best_circle = c;
    }
  };

  // Evaluate all triplet circles
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      for (int k = j + 1; k < n; ++k) { evaluate_circle(circle_from_three_points(points[i], points[j], points[k])); }
    }
  }

  // Evaluate diametral circles
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) { evaluate_circle(circle_from_two_points(points[i], points[j])); }
  }

  // Evaluate point-centered circles
  for (int i = 0; i < n; ++i) {
    std::vector<double> distances;
    for (const auto &p : points) { distances.push_back(distance_squared(p, points[i])); }
    std::sort(distances.begin(), distances.end());
    evaluate_circle(circle(points[i], std::sqrt(distances[n / 2])));
  }

  // Evaluate centroid circle
  const point centroid = compute_centroid(points);
  std::vector<double> centroid_dists;
  for (const auto &p : points) { centroid_dists.push_back(distance_squared(p, centroid)); }
  std::sort(centroid_dists.begin(), centroid_dists.end());
  evaluate_circle(circle(centroid, std::sqrt(centroid_dists[n / 2])));

  return best_circle;
}

int main()
{
  // Generate 100 random points
  std::vector<point> points;
  std::mt19937 gen(std::random_device{}());
  std::uniform_real_distribution<double> dist(0.0, 100.0);
  for (int i = 0; i < 100; ++i) { points.emplace_back(dist(gen), dist(gen)); }

  // Find optimal circle
  const circle optimal = find_most_desirable_circle(points);

  // Write data to file
  std::ofstream out("circle_data.txt");
  for (const auto &p : points) { out << p.x << " " << p.y << "\n"; }
  out << "CIRCLE " << optimal.center.x << " " << optimal.center.y << " " << optimal.radius;

  std::cout << "Data written to circle_data.txt\n";
  return 0;
}