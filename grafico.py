"""
grafico.py
Le os tempos salvos pelo programa em C e desenha os dois metodos
crescendo juntos, ponto a ponto (igual ao "hold on" + "drawnow" do MATLAB).

Como rodar (no cmd, dentro da pasta do projeto):
    python grafico.py
"""
import matplotlib.pyplot as plt


# ---------- 1) Ler os txt ----------
def ler_resultados(caminho):
    """Devolve duas listas: n (quantidade de dados) e tempo (segundos)."""
    ns, tempos = [], []
    with open(caminho) as f:
        for linha in f:
            partes = linha.split()
            # so as linhas de dados comecam com "dados/" (pula titulo e cabecalho)
            if partes and partes[0].startswith("dados/"):
                ns.append(int(partes[1]))          # 2a coluna = n
                tempos.append(float(partes[-1]))   # ultima coluna = tempo
    return ns, tempos


n_sel, t_sel = ler_resultados("dados/resultados/resultados_selection.txt")
n_avl, t_avl = ler_resultados("dados/resultados/resultados_tree_sort_avl.txt")

# eixo x em "mil elementos" para ficar mais facil de ler (50, 100, ... 500)
x_sel = [n / 1000 for n in n_sel]
x_avl = [n / 1000 for n in n_avl]


# ---------- 2) Preparar a figura (dois graficos lado a lado) ----------
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5.5))
fig.suptitle("Selection Sort x Tree Sort com AVL", fontsize=14, fontweight="bold")

for ax in (ax1, ax2):
    ax.set_xlabel("Quantidade de elementos (mil)")
    ax.set_ylabel("Tempo (s)")
    ax.grid(True, alpha=0.3)
    ax.set_xlim(0, max(x_sel) * 1.05)

ax1.set_title("Escala normal")
ax1.set_ylim(0, max(t_sel) * 1.1)

ax2.set_title("Escala logaritmica (para ver a AVL)")
ax2.set_yscale("log")
ax2.set_ylim(min(t_avl) / 2, max(t_sel) * 2)

# Linhas comecam vazias e vao ganhando pontos (o "hold on": as duas no mesmo eixo)
sel1, = ax1.plot([], [], "o-", color="tab:red",  label="Selection Sort  O(n²)")
avl1, = ax1.plot([], [], "s-", color="tab:blue", label="Tree Sort AVL  O(n log n)")
sel2, = ax2.plot([], [], "o-", color="tab:red",  label="Selection Sort  O(n²)")
avl2, = ax2.plot([], [], "s-", color="tab:blue", label="Tree Sort AVL  O(n log n)")
ax1.legend(loc="upper left")
ax2.legend(loc="upper left")


# ---------- 3) Animar: acrescenta um ponto de cada vez ----------
plt.ion()       # modo interativo (como o drawnow do MATLAB)
plt.show()

for i in range(len(x_sel)):
    sel1.set_data(x_sel[:i + 1], t_sel[:i + 1])
    avl1.set_data(x_avl[:i + 1], t_avl[:i + 1])
    sel2.set_data(x_sel[:i + 1], t_sel[:i + 1])
    avl2.set_data(x_avl[:i + 1], t_avl[:i + 1])
    plt.pause(0.6)   # espera 0,6 s antes do proximo ponto

# Escreve o tempo final ao lado do ultimo ponto de cada curva
ax1.annotate(f"{t_sel[-1]:.1f} s", (x_sel[-1], t_sel[-1]),
             textcoords="offset points", xytext=(-45, 8), color="tab:red")
ax1.annotate(f"{t_avl[-1]:.2f} s", (x_avl[-1], t_avl[-1]),
             textcoords="offset points", xytext=(-45, 8), color="tab:blue")


# ---------- 4) Salvar a imagem para o relatorio ----------
plt.ioff()
plt.tight_layout()
plt.savefig("dados/resultados/grafico.png", dpi=150)
print("Grafico salvo em dados/resultados/grafico.png")
plt.show()      # deixa a janela aberta ate voce fechar
