<h3 id="axis-angle-to-matrix">6.5 Axis-angle rotation matrix</h3>
<p>Writing \(K=[u]_\times\), the <a href="#rotation-around-an-arbitrary-axis">rotation formula</a> and the <a href="#second-power-of-cross-product-matrix">square identity</a> give</p>
\[
R=\cos\theta I+\sin\theta K+(1-\cos\theta)uu^T
 = I+\sin\theta K+(1-\cos\theta)K^2.
\]
<p>Set \(c=\cos\theta,\ s=\sin\theta,\ t=1-c\). Expanding the first matrix expression gives</p>
\[
R=\begin{pmatrix}
c+tu_x^2&amp;tu_xu_y-su_z&amp;tu_xu_z+su_y\\
tu_yu_x+su_z&amp;c+tu_y^2&amp;tu_yu_z-su_x\\
tu_zu_x-su_y&amp;tu_zu_y+su_x&amp;c+tu_z^2
\end{pmatrix}.
\]
<p>The decomposition into a fixed axis and a planar rotation proves that \(R^TR=I\) and \(\det R=1\). For \(u=e_z\) and \(\theta=\pi/2\), \(Re_x=e_y\).</p>
