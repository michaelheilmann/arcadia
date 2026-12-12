<h3 id="vector-projection-and-rejection">4.5 Vector projection and rejection</h3>
<p>Given \(v\in\mathbb R^3\) and \(u\ne0\), its orthogonal projection onto the span of \(u\) is \(Pv\), and its rejection is \((I-P)v\), where</p>
\[
P=\frac{uu^T}{u\cdot u}.
\]
<p><b>Proof.</b> \(Pv\) is a scalar multiple of \(u\), and \(u\cdot(v-Pv)=0\). This decomposition is unique, because a vector both parallel and perpendicular to a nonzero \(u\) is zero. For unit \(u\), the <a href="#second-power-of-cross-product-matrix">square identity</a> gives \(P=I+[u]_\times^2\) and \(I-P=-[u]_\times^2\). Projection onto the span of a zero direction is not defined by the displayed formula.</p>
