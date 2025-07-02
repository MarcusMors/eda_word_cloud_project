#include <algorithm>
#include <cmath>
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
      if (is_inside(p, c)) { inside_count++; }
    }

    const int current_diff = std::abs(2 * inside_count - n);
    const double compactness = c.radius;// Smaller radius = better compactness

    // Primary criteria: split quality, secondary: compactness
    if (current_diff < best_diff || (current_diff == best_diff && compactness < best_compactness)) {
      best_diff = current_diff;
      best_compactness = compactness;
      best_circle = c;
    }
  };

  // Candidate circle generation strategies
  // 1. All triplet-based circumcircles
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      for (int k = j + 1; k < n; ++k) { evaluate_circle(circle_from_three_points(points[i], points[j], points[k])); }
    }
  }

  // 2. Diametral circles (pair-based)
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) { evaluate_circle(circle_from_two_points(points[i], points[j])); }
  }

  // 3. Point-centered median-radius circles
  for (int i = 0; i < n; ++i) {
    std::vector<double> distances;
    for (const auto &p : points) { distances.push_back(distance_squared(p, points[i])); }
    std::sort(distances.begin(), distances.end());
    evaluate_circle(circle(points[i], std::sqrt(distances[n / 2])));
  }

  // 4. Centroid-based circle
  const point centroid = compute_centroid(points);
  std::vector<double> centroid_distances;
  for (const auto &p : points) { centroid_distances.push_back(distance_squared(p, centroid)); }
  std::sort(centroid_distances.begin(), centroid_distances.end());
  evaluate_circle(circle(centroid, std::sqrt(centroid_distances[n / 2])));

  return best_circle;
}

int main()
{
  // Generate test data
  std::vector<point> points;
  std::mt19937 gen(std::random_device{}());
  std::uniform_real_distribution<double> dist(0.0, 100.0);
  for (int i = 0; i < 100; ++i) { points.emplace_back(dist(gen), dist(gen)); }

  // Find optimal circle
  const circle optimal = find_most_desirable_circle(points);

  // Calculate metrics
  int inside_count = 0;
  for (const auto &p : points) {
    if (is_inside(p, optimal)) { inside_count++; }
  }

  const double area = M_PI * optimal.radius * optimal.radius;
  const double circumference = 2 * M_PI * optimal.radius;
  const double area_ratio = area / circumference;

  // Output results
  std::cout << "Most Desirable Bisecting Circle:\n";
  std::cout << "Center: (" << optimal.center.x << ", " << optimal.center.y << ")\n";
  std::cout << "Radius: " << optimal.radius << "\n";
  std::cout << "Points inside: " << inside_count << "/" << points.size() << "\n";
  std::cout << "Split difference: " << std::abs(int(points.size()) - 2 * inside_count) << "\n";
  std::cout << "Compactness (radius): " << optimal.radius << "\n";
  std::cout << "Area/Circumference ratio: " << area_ratio << "\n";

  return 0;
}