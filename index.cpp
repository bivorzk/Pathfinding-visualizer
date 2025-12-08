#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace sf;
using namespace std;

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src) {

    int V = adj.size();

    // Min-heap (priority queue) storing pairs of (distance, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<int> dist(V, INT_MAX);

    // Distance from source to itself is 0
    dist[src] = 0;
    pq.emplace(0, src);

    // Process the queue until all reachable vertices are finalized
    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();

        int d = top.first;  
        int u = top.second; 

        // If this distance not the latest shortest one, skip it
        if (d > dist[u])
            continue;

        // Explore all neighbors of the current vertex
        for (auto &p : adj[u]) {
            int v = p.first; 
            int w = p.second; 

            // If we found a shorter path to v through u, update it
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;   
                pq.emplace(dist[v], v);
            }
        }
    }

    // Return the final shortest distances from the source
    return dist;
}

int main(){
    int src = 0;
    sf::RenderWindow window(sf::VideoMode({800, 800}), "SFML works!");
    sf::CircleShape shape(100.f);
   // shape.setFillColor(sf::Color::Green);
   int size = 40;
    sf::CircleShape shape2(size);
    shape2.setFillColor(sf::Color::Red);
    sf::RectangleShape rectangle(sf::Vector2f(120.f, 60.f));
    rectangle.setFillColor(sf::Color::White);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>())
                window.close();  
        
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Escape)) {
            window.close();
        }
        if (Mouse::isButtonPressed(Mouse::Button::Left)){
              sf::Vector2i mousePos = Mouse::getPosition(window);
              cout << "Mouse Position: (" << mousePos.x << ", " << mousePos.y << ")\n";
              shape2.setPosition(sf::Vector2f(static_cast<float>(mousePos.x)-40, static_cast<float>(mousePos.y)-40));
              window.draw(shape2);
              window.display();
        }
        if (Mouse::isButtonPressed(Mouse::Button::Right)){
                sf::Vector2i mousePos = Mouse::getPosition(window);
                cout << "Mouse Position: (" << mousePos.x << ", " << mousePos.y << ")\n";
                rectangle.setPosition(sf::Vector2f(static_cast<float>(mousePos.x)-60, static_cast<float>(mousePos.y)-30));
                window.draw(rectangle);
                window.display();
        }
        window.clear(sf::Color::Black);
    
    }
}