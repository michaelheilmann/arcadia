<h3 id="sandwich-product">7.2 Sandwich product</h3>
<p>For a unit <a href="#quaternion">quaternion</a> \(q=(w,v)\) and pure quaternion \(P=(0,p)\), the product \(qPq^{-1}\) equals \((0,p')\), where</p>
\[
p'=(w^2-v\cdot v)p+2v(v\cdot p)+2w(v\times p).
\]
<p><b>Proof.</b> First \(qP=(-v\cdot p,wp+v\times p)\). Multiply this by \((w,-v)\). Its scalar part vanishes by orthogonality of \(v\times p\) to \(v\). Its vector part is</p>
\[
(v\cdot p)v+w^2p+2w(v\times p)-v\times(v\times p).
\]
<p>Use the <a href="#second-power-of-cross-product-matrix">square identity</a> to obtain the claimed result. Replacing \(q\) by \(-q\) leaves the result unchanged. Any nonzero quaternion can act by conjugation as well, since normalization cancels between the two outer factors.</p>
