<h3 id="quaternion">7.1 Quaternion algebra</h3>
<p>A quaternion is a pair \(q=(w,v)\) with scalar part \(w\in\mathbb R\) and vector part \(v\in\mathbb R^3\). Addition and real scalar multiplication act componentwise. The Hamilton product is</p>
\[
(a,u)(b,v)=(ab-u\cdot v,\;av+bu+u\times v).
\]
<p>Multiplication is associative but not commutative. For example, \((0,e_x)(0,e_y)=(0,e_z)\), whereas reversing the factors gives \((0,-e_z)\). The multiplicative identity is \(1=(1,0)\), as substitution in either factor shows.</p>
<p>Conjugation is \(\bar q=(w,-v)\); the squared norm is \(\|q\|^2=w^2+v\cdot v\). The Euclidean inner product of \((a,u)\) and \((b,v)\) is \(ab+u\cdot v\). A unit quaternion has norm one, and need not equal the multiplicative identity. A vector \(p\) is identified with the pure quaternion \((0,p)\).</p>
<p><b>Proposition.</b> For \(q\ne0\), \(q^{-1}=\bar q/\|q\|^2\).</p>
<p><b>Proof.</b> Both \(q\bar q\) and \(\bar q q\) equal \((w^2+v\cdot v,0)\) by the product formula. Division by the positive squared norm gives the identity.</p>
