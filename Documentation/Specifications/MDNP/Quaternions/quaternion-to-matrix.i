<h3 id="quaternion-to-matrix">7.5 Quaternion rotation matrix</h3>
<p>For unit \(q=(w,v)\), let \(v=(x,y,z)^T\). The <a href="#sandwich-product">sandwich product</a> is a linear map in the embedded vector, with matrix</p>
\[
R=(w^2-v\cdot v)I+2vv^T+2w[v]_\times.
\]
<p>Expanding and using \(w^2+x^2+y^2+z^2=1\) gives</p>
\[
R=\begin{pmatrix}
1-2(y^2+z^2)&amp;2(xy-wz)&amp;2(xz+wy)\\
2(xy+wz)&amp;1-2(x^2+z^2)&amp;2(yz-wx)\\
2(xz-wy)&amp;2(yz+wx)&amp;1-2(x^2+y^2)
\end{pmatrix}.
\]
<p>The derivation requires no division by the vector part, so it includes both identity quaternions \(q=(\pm1,0)\), for which \(R=I\). By the axis-angle equivalence, the matrix is orthogonal with determinant one.</p>
