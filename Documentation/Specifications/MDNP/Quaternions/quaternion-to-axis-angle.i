<h3 id="quaternion-to-axis-angle">7.4 Quaternion to axis-angle</h3>
<p>Given a unit quaternion \(q=(w,v)\), choose its sign so that \(w\ge0\). If \(v=0\), the represented rotation is the identity; choose any unit axis and angle zero. Otherwise set</p>
\[
u=\frac{v}{\|v\|},\qquad \theta=2\operatorname{atan2}(\|v\|,w)\in(0,\pi].
\]
<p>Here \(\operatorname{atan2}(y,x)\) denotes the polar angle of \((x,y)\); the displayed arguments are nonnegative and not both zero. Since \(w^2+\|v\|^2=1\), the cosine and sine of the half-angle are \(w\) and \(\|v\|\). Substitution into the <a href="#axis-angle-to-quaternion">forward conversion</a> recovers the chosen quaternion. At \(\theta=\pi\), both signs of the axis represent the same rotation; no unique axis sign is implied. A nonzero nonunit quaternion may first be normalized; the zero quaternion cannot represent a rotation by conjugation.</p>
