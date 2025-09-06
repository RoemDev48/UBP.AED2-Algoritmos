#include "Dijkstra.h"

#include <limits>
#include <algorithm>

// Valor de infinito usado para inicializar distancias de nodos
const float DijkstraNode::infinity = std::numeric_limits<float>::infinity();

// Constructor de Dijkstra (no hace nada especial)
Dijkstra::Dijkstra()
{}

// Destructor de Dijkstra (tampoco hace nada especial)
Dijkstra::~Dijkstra()
{}

/*
	Función principal que calcula el camino más corto entre start y goal.
	Devuelve true si encuentra un camino y lo almacena en 'path'.
*/
bool Dijkstra::getPath(DijkstraNode* start, DijkstraNode* goal, std::vector<DijkstraNode*>& path)
{
	DijkstraNode *currentNode, *childNode;
	float dist;

	// Inicializar heap para la lista abierta (open)
	std::make_heap(open.begin(), open.end(), CompareNodes());

	// Añadir nodo inicial a la lista abierta y poner su distancia a 0
	pushOpen(start);
	start->setDistance(0.0f);

	// Mientras haya nodos por explorar
	while(!open.empty())
	{
		// Ordenar la lista abierta según la distancia más corta
		std::sort(open.begin(), open.end(), CompareNodes());

		// Tomar el nodo con menor distancia
		currentNode = open.front();
		popOpen(currentNode); // Lo sacamos de la lista abierta y lo ponemos en cerrada

		// Si llegamos al nodo objetivo, reconstruir el camino y devolver true
		if(currentNode == goal)
		{
			reconstructPath(currentNode, path);
			return true;
		}

		// Revisar todos los hijos del nodo actual
		for(const auto& children : currentNode->getChildren())
		{
			childNode = static_cast<DijkstraNode*>(children.first); // hijo
			dist = currentNode->getDistance() + children.second;   // distancia acumulada hasta el hijo

			// Si el hijo no está cerrado y encontramos un camino más corto hacia él
			if(!childNode->isClosed() && dist < childNode->getDistance())
			{
				childNode->setDistance(dist);     // actualizar distancia
				childNode->setParent(currentNode); // recordar de dónde venimos
				pushOpen(childNode);               // agregar hijo a la lista abierta
			}
		}
	}

	// Si se vació la lista abierta y no se encontró goal, devolver false
	return false;
}

/*
	Añade un nodo a la lista abierta y lo mantiene ordenado como heap
*/
void Dijkstra::pushOpen(DijkstraNode* node)
{
	open.push_back(node);
	std::push_heap(open.begin(), open.end(), CompareNodes());
}

/*
	Saca un nodo de la lista abierta y lo marca como cerrado.
	Se pasa a la lista cerrada.
*/
void Dijkstra::popOpen(DijkstraNode* node)
{
	std::pop_heap(open.begin(), open.end(), CompareNodes());
	open.pop_back();
	node->setClosed(true);
	closed.push_back(node);
}

/*
	Liberar memoria / recursos asociados a los nodos abiertos y cerrados
*/
void Dijkstra::releaseNodes()
{
	for(const auto& node : open)
		node->release();
	for(const auto& node : closed)
		node->release();
}

/*
	Limpia todas las listas y libera nodos
*/
void Dijkstra::clear()
{
	releaseNodes();
	open.clear();
	closed.clear();
}