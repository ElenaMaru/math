Поиск ортогональной (ближайшей) проекции точки $\mathbf{q} \in \mathbb{R}^3$ на поверхность $\(S\)$ методом Ньютона сводится к задаче минимизации квадрата расстояния или решению системы нелинейных уравнений. 

1. Постановка задачи через минимизацию расстояния

Пусть поверхность задана параметрически $\(\mathbf{p}(u, v) \in \mathbb{R}^3\)$, $\((u, v) \in \Omega \subset \mathbb{R}^2\)$. Задача поиска ближайшей точки на поверхности имеет вид:
$\min_{u,v} f(u,v), \quad f(u,v) = \frac{1}{2} \|\mathbf{p}(u,v)-\mathbf{q}\|^{2}$
В точке минимума градиент равен нулю: 
$\(\nabla f(u, v) = \mathbf{0}\)$
Геометрически это означает, что вектор $\(\mathbf{p}(u, v) - \mathbf{q}\)$ ортогонален касательной плоскости в точке $\(\mathbf{p}(u, v)\)$:
$$
\begin{aligned}
g_{1}(u,v) &= (\mathbf{p}(u,v)-\mathbf{q})\cdot \mathbf{p}_{u} = 0, \\
g_{2}(u,v) &= (\mathbf{p}(u,v)-\mathbf{q})\cdot \mathbf{p}_{v} = 0.
\end{aligned}
$$
где $\(\mathbf{p}_u = \frac{\partial \mathbf{p}}{\partial u}\)$ и $\(\mathbf{p}_v = \frac{\partial \mathbf{p}}{\partial v}\)$.
 
2. Итерационный шаг метода Ньютона (оптимизация \(f\))

Обозначим \(\mathbf{x} = (u, v)^T\). На каждой итерации \(k\) решаем систему линейных уравнений для приращения \(\Delta \mathbf{x}_k\):
\(H_{f}(\mathbf{x}_{k})\,\Delta \mathbf{x}_{k}=-\nabla f(\mathbf{x}_{k}),\qquad \mathbf{x}_{k+1}=\mathbf{x}_{k}+\alpha _{k}\Delta \mathbf{x}_{k},\)
где:
• \(\nabla f = \begin{pmatrix} (\mathbf{p} - \mathbf{q}) \cdot \mathbf{p}_u \\ (\mathbf{p} - \mathbf{q}) \cdot \mathbf{p}_v \end{pmatrix}\) — градиент,
• \(H_{f}\) — матрица Гессе размером \(2 \times 2\) с элементами:
\((H_{f})_{11}=\mathbf{p}_{u}\cdot \mathbf{p}_{u}+(\mathbf{p}-\mathbf{q})\cdot \mathbf{p}_{uu},\)
\((H_{f})_{12}=(H_{f})_{21}=\mathbf{p}_{u}\cdot \mathbf{p}_{v}+(\mathbf{p}-\mathbf{q})\cdot \mathbf{p}_{uv},\)
\((H_{f})_{22}=\mathbf{p}_{v}\cdot \mathbf{p}_{v}+(\mathbf{p}-\mathbf{q})\cdot \mathbf{p}_{vv},\)
• \(\alpha_k \in (0, 1]\) — параметр шага 
