# Documentacion de la libreria
## Uso
En la carpeta "examples" encontrarás varios casos prácticos que muestran cómo usar PathFinder, para encontrar el camino más corto en una red de carreteras.

###### Ejemplo
Aquí tienes un breve resumen de lo que se necesita para hacer funcionar un algoritmo incluido en tu propia colección de nodos.  
Lo más importante que debes implementar tú mismo es:  

- Cómo se relacionan tus nodos entre sí.  
- Cómo calcular la distancia entre dos nodos conectados.  

El **A\*** se encargará de todo lo demás.

```c++
#include <vector>
#include <iostream>
#include "PathFinder.h"
#include "AStar.h"

class MyNode : AStarNode
{
	/*
		Implementar los métodos virtuales puros de AStarNode.
	*/
};

int main()
{
	PathFinder<MyNode> myFinder; // Usado para encontrar un camino en un grafo de MyNode
	
	std::vector<MyNode*> path;
	MyNode nodes[100];
	
	for(int i = 0; i < 100; ++i)
	{
		// Aquí enlaza los nodos entre sí según lo necesites,
		// usando Node::addChild().
		// Esto es la "configuración" de tu grafo.
	}
	
	// Supongamos que queremos el camino desde el primer nodo hasta el último...
	myFinder.setStart(nodes[0]);
	myFinder.setGoal(nodes[99]);

	// ... ¡y eso es todo!
	bool result = myFinder.findPath<AStar>(path); // Solo especifica el algoritmo que deseas usar
	
	if(result)
		std::cout << "¡Éxito! Se ha encontrado un camino." << std::endl;
	else
		std::cout << "Parece que no hay ningún camino disponible." << std::endl;
	
	return 0;
}
```

# Ejemplos de Uso de PathFinder
Estos ejemplos muestran cómo usar e integrar **PathFinder** para resolver problemas que implican planificación de rutas.  
No necesariamente representan la mejor forma de programar en C++, ya que el objetivo es ilustrar el uso de la librería.  
Por ejemplo, se incluyen pocas verificaciones de argumentos, por lo que los programas podrían fallar si se les pasan parámetros incorrectos.
---

## 🏙️ Ejemplo: Ciudades
### 📖 Descripción
Este ejemplo representa un caso del famoso problema del camino más corto
Busca la ruta más corta entre dos ciudades en una red de carreteras.
Se incluye un archivo de texto (txtLogExample.txt) con las distancias entre algunos barrios de la ciudad de cordoba.

### ▶️ Uso
Ejecutar el programa con **3 argumentos**:

1. Ruta al archivo de texto con la red de ciudades
2. Ciudad de inicio  
3. Ciudad de destino  

.\PathFinder.exe .\Examples\txtLogExample.txt A D