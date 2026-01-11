// Node_Connector.cpp
// Simple SFML program: generate random nodes and draw a complete graph (every node connected to every other).

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <iostream>

constexpr int WIDTH = 1200;
constexpr int HEIGHT = 800;

// Generate `count` positions within the window, optionally enforcing a minimum distance.
std::vector<sf::Vector2f> generateNodes(int count, unsigned int seed, float minDist = 20.0f) {
    std::vector<sf::Vector2f> nodes;
    nodes.reserve(count);

    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> distX(20.0f, WIDTH - 20.0f);
    std::uniform_real_distribution<float> distY(20.0f, HEIGHT - 20.0f);

    int attempts = 0;
    while ((int)nodes.size() < count && attempts < count * 200) {
        sf::Vector2f p{distX(rng), distY(rng)}; // random position
        // check min distance
        bool valid = true;
        for (auto &q : nodes) {
            float dx = p.x - q.x;
            float dy = p.y - q.y;
            if (dx * dx + dy * dy < minDist * minDist) { valid = false; break; }
        }
        if (valid) nodes.push_back(p);
        attempts++;
    }

    // If we didn't reach the requested count, fill the rest without spacing.
    // we already did this in the loop above, but just in case
    while ((int)nodes.size() < count) {
        nodes.emplace_back(distX(rng), distY(rng));
    }

    return nodes;
}

int main() {
    sf::ContextSettings settings;
    settings.antialiasingLevel = 2;
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Node Connector", sf::Style::Default, settings);
    window.setFramerateLimit(120);

    int nodeCount = 50;
    unsigned int seed = (unsigned int)std::random_device{}();
    auto nodes = generateNodes(nodeCount, seed);

    const float nodeRadius = 3.0f;

    std::cout << "Node Connector - nodes=" << nodeCount << " seed=" << seed << "\n";

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Escape) window.close();
                if (ev.key.code == sf::Keyboard::R) {
                    seed = (unsigned int)std::random_device{}();
                    nodes = generateNodes(nodeCount, seed);
                    std::cout << "Regenerated: nodes=" << nodeCount << " seed=" << seed << "\n";
                }
                if (ev.key.code == sf::Keyboard::Up) {
                    nodeCount = std::min(1000, nodeCount + 5);
                    nodes = generateNodes(nodeCount, seed);
                    std::cout << "nodes=" << nodeCount << "\n";
                }
                if (ev.key.code == sf::Keyboard::Down) {
                    nodeCount = std::max(1, nodeCount - 5);
                    nodes = generateNodes(nodeCount, seed);
                    std::cout << "nodes=" << nodeCount << "\n";
                }
            }
        }

        window.clear(sf::Color(20,20,35));

        // Draw all edges (complete graph)
        for (size_t i = 0; i < nodes.size(); ++i) {
            for (size_t j = i + 1; j < nodes.size(); ++j) {
                sf::Vertex seg[] = { sf::Vertex(nodes[i], sf::Color(80,80,90,150)), sf::Vertex(nodes[j], sf::Color(80,80,90,150)) };
                window.draw(seg, 2, sf::Lines);
            }
        }

        // Draw nodes on top
        for (auto &p : nodes) {
            sf::CircleShape c(nodeRadius);
            c.setOrigin(nodeRadius, nodeRadius);
            c.setPosition(p);
            c.setFillColor(sf::Color(200,200,200, 100));
            c.setOutlineThickness(1.f);
            c.setOutlineColor(sf::Color(40,40,45));
            window.draw(c);
        }

        window.display();
    }

    return 0;
}
