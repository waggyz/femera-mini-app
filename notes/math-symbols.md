# Title

- Primary field (potential): u
- Response field (flux): f
- RHS: b
- Gradient: \(\mathbf{g} = \nabla u\)
- Constitutive tensor (conductivity/diffusivity): \(\mathbf{K}\)
- Generalized flux density: \(\mathbfit{\sigma }\) (second order tensor) or \(\mathbf{q} (first order tensor) = -\mathbf{K}\nabla u\)
- Generalized potential field strength (gradient): epsilon or g
- Source term: s (or b?)
- Element Jacobian: \(\mathbf{J}\)


Conventions in Tensor FEA

- Scalar Potential (Heat, Diffusion, Electrostatics, Porous Flow):
	- Strong form: \(-q_{i,i} + s = 0\) (or \(-\nabla \cdot \mathbf{q} + s = 0\))
	- Constitutive relation: \(\mathbf{q} = -\mathbf{K} \cdot \nabla u\), where \(\mathbf{K}\) (\(K_{ij}\)) is the 2nd-order material property tensor.
- Vector Potential (Elasticity, Stokes Flow, General Momentum):
	- Strong form: \(\sigma_{ij,j} + b_i = 0\) (or \(\nabla \cdot \boldsymbol{\sigma} + \mathbf{b} = 0\))
	- Constitutive relation: \(\boldsymbol{\sigma} = \mathbb{C} : \nabla \mathbf{u}\), where \(\mathbb{C}\) (\(C_{ijkl}\)) is the 4th-order constitutive tensor.
- General Conservation Law (Any Tensor Order):
	- Symbolic: \(\partial_t \mathbf{U} + \nabla \cdot \mathbf{Q} = \mathbf{S}\) (or using \(\mathbf{F}\) for the flux tensor if external force vectors aren't present).
	- Normal boundary flux: Written as \(\bar{q} = \mathbf{q} \cdot \mathbf{n}\) (or \(t_i = \sigma_{ij} n_j\) for 2nd-order flux tensors), cleanly avoiding collision with the Jacobian \(\mathbf{J}\) (\(J_{ij} = \frac{\partial x_i}{\partial \xi_j}\)).
