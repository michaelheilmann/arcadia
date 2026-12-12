<h3 id="rotation-around-an-arbitrary-axis">6.4 Rodrigues&#39; rotation formula</h3>
<p>For the <a href="#axis-angle">axis-angle pair</a> \((u,\theta)\), the rotated vector is</p>
\[
R v=v\cos\theta+(u\times v)\sin\theta+u(u\cdot v)(1-\cos\theta).
\]
<p><b>Proof.</b> Decompose \(v=v_\parallel+v_\perp\) using <a href="#vector-projection-and-rejection">orthogonal projection</a>. The parallel component is fixed. For nonzero \(v_\perp\), the vectors \(v_\perp\) and \(u\times v_\perp\) are perpendicular, have equal lengths, and determine the positively oriented rotation plane. Thus the rotated perpendicular component is \(v_\perp\cos\theta+(u\times v_\perp)\sin\theta\). The same expression is zero if \(v_\perp=0\). Substitute \(v_\parallel=u(u\cdot v)\) and \(u\times v_\parallel=0\) to obtain the formula. For an axis through a point \(a\), the corresponding point transformation is \(p\mapsto a+R(p-a)\).</p>
