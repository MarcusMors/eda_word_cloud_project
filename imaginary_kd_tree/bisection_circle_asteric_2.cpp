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

struct circle_score
{
  circle c;
  double spatial_efficiency;
  double density_score;
  double combined_score;
};

circle_score find_optimal_cluster_circle(const std::vector<point> &points)
{
  /* ESTOS SON LOS PARAMETROS IMPORTANTES */
  /* THESE ARE THE IMPORTANT PARAMETERS */
  const int n = points.size();
  const double target_coverage = 0.3;// Adjust based on needs (30% points inside)
  const double spatial_weight = 0.6;// Weight for spatial efficiency
  const double density_weight = 0.4;// Weight for point density

  circle_score best_score = { circle(), 0, 0, 0 };

  auto evaluate_circle = [&](const circle &c) {
    if (c.radius <= 1e-9) return;

    // Calculate coverage metrics
    int inside_count = 0;
    for (const auto &p : points) { inside_count += is_inside(p, c); }
    const double coverage = static_cast<double>(inside_count) / n;

    // Spatial efficiency metrics
    const double area = M_PI * c.radius * c.radius;
    const double circumference = 2 * M_PI * c.radius;
    const double spatial_efficiency = 1 / (c.radius * (1 + std::abs(coverage - target_coverage)));

    // Density metric (points per unit area)
    const double density = inside_count / area;

    // Combined scoring
    const double coverage_penalty = std::abs(coverage - target_coverage);
    const double combined_score =
      (spatial_weight * spatial_efficiency) + (density_weight * density) - (0.5 * coverage_penalty);

    if (combined_score > best_score.combined_score) { best_score = { c, spatial_efficiency, density, combined_score }; }
  };

  // Generate candidate circles using multiple strategies
  // 1. Random sampling of candidate centers
  std::mt19937 gen(std::random_device{}());
  std::uniform_real_distribution<double> dist(0.0, 100.0);
  for (int i = 0; i < 100; ++i) {
    point center(dist(gen), dist(gen));
    std::vector<double> distances;
    for (const auto &p : points) { distances.push_back(distance_squared(p, center)); }
    std::sort(distances.begin(), distances.end());
    for (int q = 10; q < 90; q += 10) {// Test different quantiles
      evaluate_circle(circle(center, std::sqrt(distances[q * n / 100])));
    }
  }

  // 2. Triplet-based circumcircles
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      for (int k = j + 1; k < n; ++k) { evaluate_circle(circle_from_three_points(points[i], points[j], points[k])); }
    }
  }

  // 3. Convex hull extremes (approximate)
  std::vector<point> hull_points = points;
  std::sort(hull_points.begin(), hull_points.end(), [](const point &a, const point &b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
  });
  for (int i = 0; i < 10; ++i) {
    evaluate_circle(circle_from_three_points(hull_points[i], hull_points[n / 2 + i], hull_points[n - 1 - i]));
  }

  return best_score;
}

/* int main()
{
  // Generate clustered test data
  std::vector<point> points;
  std::mt19937 gen(std::random_device{}());
  std::normal_distribution<double> cluster1(30.0, 5.0);
  std::normal_distribution<double> cluster2(70.0, 8.0);

  // Generate 2 clusters
  for (int i = 0; i < 100; ++i) {
    points.emplace_back(cluster1(gen), cluster1(gen));
    points.emplace_back(cluster2(gen), cluster2(gen));
  }

  // Find optimal cluster circle
  const circle_score result = find_optimal_cluster_circle(points);

  // Calculate metrics
  int inside_count = 0;
  for (const auto &p : points) { inside_count += is_inside(p, result.c); }

  const double area = M_PI * result.c.radius * result.c.radius;
  const double density = inside_count / area;

  std::cout << "Optimal Cluster Circle:\n";
  std::cout << "Center: (" << result.c.center.x << ", " << result.c.center.y << ")\n";
  std::cout << "Radius: " << result.c.radius << "\n";
  std::cout << "Points inside: " << inside_count << "/" << points.size() << "\n";
  std::cout << "Spatial Efficiency: " << result.spatial_efficiency << "\n";
  std::cout << "Density (points/unit²): " << result.density_score << "\n";
  std::cout << "Combined Score: " << result.combined_score << "\n";

  return 0;
} */


int main()
{
  // Generate test data
  std::vector<point> points;
  std::mt19937 gen(std::random_device{}());
  std::uniform_real_distribution<double> dist(0.0, 100.0);
  for (int i = 0; i < 100; ++i) { points.emplace_back(dist(gen), dist(gen)); }

  // Find optimal circle
  const circle optimal = find_optimal_cluster_circle(points);

  // Write data to file
  std::ofstream out("circle_data.txt");
  for (const auto &p : points) { out << p.x << " " << p.y << "\n"; }
  out << "CIRCLE " << optimal.center.x << " " << optimal.center.y << " " << optimal.radius;

  return 0;
}