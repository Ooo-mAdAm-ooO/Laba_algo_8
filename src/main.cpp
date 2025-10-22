#include "Laba3.h"

#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <queue>
#include <chrono>


using namespace std;
using namespace std::chrono;

class Graph
{
public:
	Graph() = default;
	Graph(int n, float probability) { genAdjMatrix(n, probability); }

	void genAdjMatrix(int n, float probability) {
		vertexCount = n;
		matrix.assign(n, vector<int>(n, 0));
		random_device rd;
		mt19937 gen(rd());
		uniform_real_distribution<float> prob(0.0f, 1.0f);

		for (int i = 0; i < n; i++)
		{
			for (int j = i + 1; j < n; j++)
			{
				if (prob(gen) < probability)
					matrix[i][j] = matrix[j][i] = 1;
			}
		}

		countEdges();
		genAdjList();
	}

	void print() const {
		cout << "\n=== Матрица смежности ===\n   ";
		for (int j = 0; j < vertexCount; j++) cout << setw(2) << j << " ";
		cout << "\n";
		for (int i = 0; i < vertexCount; i++) {
			cout << setw(2) << i << " ";
			for (int j = 0; j < vertexCount; j++)
				cout << setw(2) << matrix[i][j] << " ";
			cout << "\n";
		}

		cout << "\n=== Список смежности ===\n";
		for (int i = 0; i < vertexCount; i++) {
			cout << setw(2) << i << ": ";
			if (adjList[i].empty()) cout << "пусто";
			else for (int j : adjList[i]) cout << j << "(" << matrix[i][j] << ") ";
			cout << "\n";
		}
		cout << "Вершин: " << vertexCount << ", Рёбер: " << edgeCount << "\n";
	}
	void fArray()
	{
		visited.assign(vertexCount, false);
	}
	// Обход графа в ширину (BFS)
	void BFS(int start)
	{
		fArray();
		queue<int> q;
		visited[start] = true;
		q.push(start);

		cout << "Обход в ширину начиная с вершины " << start << ":\n";

		while (!q.empty())
		{
			int v = q.front();
			q.pop();

			cout << v << " посетил\n";

			for (int i = 0; i < vertexCount; i++)
			{
				if (matrix[v][i] == 1 && !visited[i])
				{
					q.push(i);
					visited[i] = true;
				}
			}
		}
	}
	// Обход графа в ширину (BFS) используя очередь из лабы номер 3
	void BFS_my(int start)
	{
		fArray();
		Queue<int> q;
		visited[start] = true;
		q.push(start);

		cout << "Обход в ширину начиная с вершины " << start << ":\n";

		while (!q.empty())
		{
			int v = q.front();
			q.pop();

			cout << v << " посетил\n";

			for (int i = 0; i < vertexCount; i++)
			{
				if (matrix[v][i] == 1 && !visited[i])
				{
					q.push(i);
					visited[i] = true;
				}
			}
		}
	}
	//  по списку смежности
	void BFS_adj(int start)
	{
		fArray();
		queue<int> q;
		visited[start] = true;

		q.push(start);

		while (!q.empty())
		{
			int v = q.front();
			q.pop();

			cout << v << " посетил\n";

			for (auto nb : adjList[v])
			{
				if (!visited[nb])
				{
					visited[nb] = true;
					q.push(nb);
				}
			}

		}
	}

private:
	vector<vector<int>> matrix;
	vector<vector<int>> adjList;
	vector<bool> visited;
	int vertexCount = 0;
	int edgeCount = 0;

	void genAdjList()
	{
		adjList.assign(vertexCount, {});
		for (int i = 0; i < vertexCount; i++)
		{
			for (int j = 0; j < vertexCount; j++)
			{
				if (matrix[i][j] != 0) adjList[i].push_back(j);
			}
		}
	}
	void countEdges()
	{
		edgeCount = 0;
		for (int i = 0; i < vertexCount; i++)
			for (int j = i + 1; j < vertexCount; j++)
				if (matrix[i][j]) edgeCount++;
	}


};


// Обёртка для метода класса
void TimeToTime(void (Graph::* func)(int), Graph& obj, int param)
{
	auto start = high_resolution_clock::now();
	(obj.*func)(param); // вызываем метод
	auto stop = high_resolution_clock::now();

	auto duration = duration_cast<microseconds>(stop - start);
	cout << "Время выполнения метода: " << duration.count() << " микросекунд\n";
}

int main()
{
	setlocale(LC_ALL, "RUSSIAN");

	Graph gp;

	int en_Vt = 0;
	float en_Proab = 0.0f;


	

	cout << "Ведите количество вершин" << "\n";
	cin >> en_Vt;
	cout << "Введите вероятность связи (0.1 - 0.9" << "\n";
	cin >> en_Proab;
	
	gp.genAdjMatrix(en_Vt, en_Proab);
	gp.print();

	cout << "\n Обход в ширину по матрице смежности \n";
	gp.fArray();
	TimeToTime(&Graph::BFS, gp, 0);

	cout << "\n Обход в ширину по матрице смежности используя очередь из лб_3 \n";
	gp.fArray();
	TimeToTime(&Graph::BFS_my, gp, 0);

	cout << "\n Обход в ширину по списку смежности \n";
	gp.fArray();
	TimeToTime(&Graph::BFS_adj, gp, 0);


	return 0;
}