import numpy as np
import matplotlib.pyplot as plt

history = np.loadtxt("history.csv", delimiter=",")
t = np.arange(len(history)) * 0.1
sum_n = history.sum(axis=1)
a_exact = 1.0 / (1.0 + 0.5 * t)
i = np.arange(1, history.shape[1] + 1)

plt.subplot(1, 2, 1)
plt.plot(t, sum_n, label="Численно (Эйлер)")
plt.plot(t, a_exact, "--", label="Теория a(t)")
plt.xlabel("Время t")
plt.ylabel("Суммарная концентрация")
plt.legend()
plt.grid(True)

plt.subplot(1, 2, 2)
plt.plot(i, history[0], "o-", label="t = 0")
plt.plot(i, history[3], "s-", label=f"t = {t[3]:.1f}")
plt.xlabel("Размер капитала i")
plt.ylabel("Концентрация n_i")
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()
