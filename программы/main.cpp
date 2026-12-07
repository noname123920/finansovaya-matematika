#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

int main() {
	int N = 20;
	double dt = 0.1;
	double T = 5.0;
	int steps = T / dt;
	
	vector<double> n(N + 1, 0.0);
	vector<double> n_next(N + 1, 0.0);
	
	n[1] = 1;
	
	vector<vector<double>> history(steps + 1, vector<double>(N + 1, 0.0));
	history[0] = n;
		
	for (int step = 1; step <= steps; step++) {
		for (int i = 1; i <= N; i++) {
			double S1 = 0.0;
			for (int k = 1; k <= N; k++) {
				for (int j = 1; j <= N; j++) {
					if (k + j == i) {
						S1 += n[k] * n[j];
					}
				}
			}
		
			double S2 = 0.0;
			for (int j = 1; j <= N; j++) {
				S2 += n[i] * n[j];
			}

			n_next[i] = n[i] + dt * (0.5 * S1 - S2);
		}
		
		n = n_next;
		history[step] = n;
	}

	for (int i = 1; i <= N; i++) {
		cout << n_next[i] << " ";
	}
	cout << endl;
	
	double sum_n = 0.0;
	for (int i = 1; i <= N; i++) {
		sum_n += n[i];
	}

	double a_exact = 1.0 / (1.0 + 0.5 * T);
	
	cout << sum_n << endl;
	cout << a_exact << endl;
	
	ofstream file("history.csv");
	for (int step = 0; step <= steps; step++) {
		for (int i = 1; i <= N; i++) {
			file << history[step][i];
			if (i < N) file << ",";
		}
		file << endl;
	}
	file.close();

	return 0;
}
