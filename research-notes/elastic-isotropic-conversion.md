# Isotropic material property conversion (theoretical)

>https://en.wikipedia.org/wiki/Template:Elastic_moduli

Values below are representative engineering reference figures in SI units (GPa). Shear modulus (G), bulk modulus (K), and Lamé's first parameter (λ) are computed directly from typical E and ν values.

Elastic Property Formulas

- From E and ν:
\(G=\frac{E}{2(1+\nu )},\quad K=\frac{E}{3(1-2\nu )},\quad \lambda =\frac{E\nu }{(1+\nu )(1-2\nu )}\)
- From K and G:
\(E=\frac{9KG}{3K+G},\quad \nu =\frac{3K-2G}{2(3K+G)},\quad \lambda =K-\frac{2}{3}G\)

To calculate longitudinal (P-wave) and shear (S-wave) velocities in an isotropic solid, you also need the material's mass density (ρ).

Wave Velocity & Conversion Formulas

- Longitudinal (P-wave) velocity (\(V_{p}\)):
\(V_{p}=\sqrt{\frac{K+\frac{4}{3}G}{\rho }}=\sqrt{\frac{\lambda +2G}{\rho }}=\sqrt{\frac{E(1-\nu )}{\rho (1+\nu )(1-2\nu )}}\)
- Transverse (S-wave) velocity (\(V_{s}\)):
\(V_{s}=\sqrt{\frac{G}{\rho }}=\sqrt{\frac{E}{2\rho (1+\nu )}}\)
- Thin-rod bar velocity (V₀): For 1D longitudinal waves in a thin bar or rod (where lateral expansion is unconstrained), use \(V_0 = \sqrt{E / \rho}\) instead of \(V_{p}\).

