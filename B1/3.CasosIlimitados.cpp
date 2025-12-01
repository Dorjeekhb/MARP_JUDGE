/*@ <authors>
 *
 * MARP26 Dorjee Khampa 
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

#include "Matriz.h"

bool resuelveCaso() {

   int T;
   if (!(cin >> T))  // fin de la entrada
      return false;

   int N;
   cin >> N;

   vector<int> profundidad(N + 1);
   vector<int> oro(N + 1);
   vector<int> tiempo(N + 1); 
   
   for (int i = 1; i <= N; ++i) {
      int p, v;
      cin >> p >> v;
      profundidad[i] = p;
      oro[i] = v;
      tiempo[i] = 3 * p;
   }

   Matriz<int> dp(N + 1, T + 1, 0);

   for (int i = 1; i <= N; ++i) {
      for (int t = 0; t <= T; ++t) {
         dp[i][t] = dp[i - 1][t];

         // Intentar coger el cofre i
         if (tiempo[i] <= t) {
            int coger = dp[i - 1][t - tiempo[i]] + oro[i];
            if (coger > dp[i][t])
               dp[i][t] = coger;
         }
      }
   }

   int maxOro = dp[N][T];

   int t = T;
   vector<int> elegidos;  // índices de cofres escogidos

   for (int i = N; i >= 1; --i) {
      if (tiempo[i] <= t &&
          dp[i][t] == dp[i - 1][t - tiempo[i]] + oro[i]) {
         elegidos.push_back(i);
         t -= tiempo[i];
      }
      // si no, ese cofre no se toma y seguimos con i-1, mismo t
   }

   reverse(elegidos.begin(), elegidos.end());

   cout << maxOro << '\n';
   cout << elegidos.size() << '\n';
   for (int idx : elegidos) {
      cout << profundidad[idx] << ' ' << oro[idx] << '\n';
   }
   cout << "---\n";

   return true;
}

//@ </answer>
//  Lo que se escriba debajo de esta línea ya no forma parte de la solución.

int main() {
   // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
   ifstream in("casos.txt");
   if (!in.is_open())
      cout << "Error: no se ha podido abrir el archivo de entrada." << std::endl;
   auto cinbuf = cin.rdbuf(in.rdbuf());
#endif

   while (resuelveCaso());

   // para dejar todo como estaba al principio
#ifndef DOMJUDGE
   cin.rdbuf(cinbuf);
#endif
   return 0;
}
