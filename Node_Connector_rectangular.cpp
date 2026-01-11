
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>

struct perimeterNode {
  sf::Vector2f position;
  int edge;  // the edges will be numbered from 0 to 3 so we can give them an index
};
constexpr int factor = 10;  // scaling factor for better precision
sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
int margin = 100;  // pixels to subtract from each display dimension
int WIDTH = desktop.width - margin;
int HEIGHT = desktop.height - margin * 3;

// Create a rectangular shape to place points on its perimeter
sf::RectangleShape createRectangle(float width, float height, sf::Color color = sf::Color(50, 50, 70, 200)) {
  sf::RectangleShape rectangle(sf::Vector2f(width, height));
  sf::Vector2f center(width / 2.0f, height / 2.0f);
  rectangle.setOrigin(center);
  sf::Vector2f windowCenter(WIDTH / 2.0f, HEIGHT / 2.0f);
  rectangle.setPosition(windowCenter);
  rectangle.setFillColor(color);
  return rectangle;
}

// we want to get points at equal intervals along the perimeter
std::vector<perimeterNode> generatePerimeterNodes(int count, const sf::FloatRect& rect, float margin = 0.0f) {
  std::vector<perimeterNode> points;
  if (count <= 0) return points;

  float left = rect.left + margin;
  float top = rect.top + margin;
  float bottom = top + height;
  float width = std::max(0.0f, rect.width - 2 * margin);
  float height = std::max(0.0f, rect.height - 2 * margin);
  float perimeter = 2.0f * (width + height);
  if (perimeter <= 0.0f) return points;

  float step = perimeter / static_cast<float>(count);
  for (int i = 0; i < count; ++i) {
    float dist = i * step;
    perimeterNode node;
// method 1 if we start at top-left corner and go clockwise
    if (dist < width) {
      // Side 1: Top edge (Left to Right)
      float x = left + dist;
      float y = top;
      node.position = sf::Vector2f(x, y);
      node.edge = 0;
    } else if (dist < width + height) {
      // Side 2: Right edge (Top to Bottom)
      float x = left + width;
      float y = top + (dist - width);
      node.position = sf::Vector2f(x, y);
      node.edge = 1;
    } else if (dist < 2 * width + height) {
      // Side 3: Bottom edge (Right to Left)
      float x = left + width - (dist - (width + height));
      float y = top + height;
      node.position = sf::Vector2f(x, y);
      node.edge = 2;
    } else {
      // Side 4: Left edge (Bottom to Top)
      float x = left;
      float y = top + height - (dist - (2 * width + height));
      node.position = sf::Vector2f(x, y);
      node.edge = 3;
    }
    points.push_back(node);
  }
  return points;
}
// method 2 if we start at bottom-left corner and go counter-clockwise

/*  if (dist < width) {
    // Side 1: Bottom edge (Left to Right)
    node.position = sf::Vector2f(left + dist, bottom);
    node.edge = 0;
} 
else if (dist < width + height) {
    // Side 2: Right edge (Bottom to Top)
    node.position = sf::Vector2f(left + width, bottom - (dist - width));
    node.edge = 1;
} 
else if (dist < 2 * width + height) {
    // Side 3: Top edge (Right to Left)
    node.position = sf::Vector2f(left + width - (dist - (width + height)), top);
    node.edge = 2;
} 
else {
    // Side 4: Left edge (Top to Bottom)
    // Add to top to move "down" towards the bottom
    node.position = sf::Vector2f(left, top + (dist - (2 * width + height)));
    node.edge = 3;
}
*/

int main() {
  // 1. Setup
  sf::ContextSettings settings;
  settings.antialiasingLevel = 0;
  sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Node Connector - Rectangular", sf::Style::Default, settings);
  window.setFramerateLimit(60);

  sf::Clock animationClock;
  float updateInterval = 0.1f;
  int nodeCount = 1;
  bool isPaused = false;

  const float rectWidth = 400.0f * factor;
  const float rectHeight = 200.0f * factor;
  const float margin = 25.0f;
  sf::Vector2f center(WIDTH / 2.0f, HEIGHT / 2.0f);
  sf::FloatRect rect(center.x - rectWidth / 2.0f, center.y - rectHeight / 2.0f, rectWidth, rectHeight);

  // 2. Persistent Objects (Declare outside the loop to reuse memory)
  auto nodes = generatePerimeterNodes(nodeCount, rect, margin);
  sf::RectangleShape rectangle = createRectangle(rectWidth, rectHeight);
  sf::VertexArray lines(sf::Lines);
  sf::Color edgeColor(200, 200, 220, 150);

  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();

      if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
        isPaused = !isPaused;
      }
    }

    // Only run every 0.1 seconds
    if (!isPaused && animationClock.getElapsedTime().asSeconds() > updateInterval) {
      nodeCount = (nodeCount >= 70) ? 1 : nodeCount + 1;
      nodes = generatePerimeterNodes(nodeCount, rect, margin);

      // Re-calculate the lines ONLY when nodes change
      lines.clear();
      for (size_t i = 0; i < nodes.size(); ++i) {
        for (size_t j = i + 1; j < nodes.size(); ++j) {
          bool sameEdge = (nodes[i].edge == nodes[j].edge);
          bool isNeighbor = (j == i + 1) || (i == 0 && j == nodes.size() - 1);

          // Logic: Connect if different edges OR if they are neighbors on the same edge
          if (!sameEdge || isNeighbor) {
            lines.append(sf::Vertex(nodes[i].position, edgeColor));
            lines.append(sf::Vertex(nodes[j].position, edgeColor));
          }
        }
      }
      animationClock.restart();
    }

    // 5. Render Logic (Runs every frame for smoothness)
    window.clear(sf::Color(20, 20, 30));

    window.draw(rectangle);  // Draw the background rect
    window.draw(lines);      // Draw all lines in one GPU call

    for (const auto& p : nodes) {
      sf::CircleShape c(6.0f);
      c.setOrigin(6.0f, 6.0f);
      c.setPosition(p.position);
      c.setFillColor(sf::Color(0, 0, 200));
      window.draw(c);
    }

    window.display();
  }
  return 0;
}
