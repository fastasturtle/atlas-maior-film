"""Build the animated closing mark as SVG paths, one per exposure."""
from pathlib import Path

D = '#203d50'
P = '#f6f3e9'
N = '#172c3e'
B = '#98bed1'
V = '#a2aacc'
Y = '#e2b675'

def path(d, f='none', s='none', w=1, a=1):
    return f'<path d="{d}" fill="{f}" stroke="{s}" stroke-width="{w}" opacity="{a}"/>'

def group(b, attr):
    return '<g ' + attr + '>' + b + '</g>'

def svg(b, w=224, h=224):
    return f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" stroke-linejoin="round" stroke-linecap="round">{b}</svg>'

def art(morph, time):
    ink, p, red = (P, N, '#fa7965')
    e = morph

    def grad(a, b, k):
        return '#' + ''.join((f'{round(int(a[j:j + 2], 16) * (1 - k) + int(b[j:j + 2], 16) * k):02x}' for j in (1, 3, 5)))

    def smooth(u):
        u = max(0, min(1, u))
        return u * u * u * (10 + u * (-15 + 6 * u))
    chroma = smooth((time - 6.46) / 6.64) if time else 1
    reveal = smooth((time - 9.08) / 4.3) if time else 1
    ink = grad('#516077', P, chroma)
    red = grad('#a68280', red, chroma)

    def mix(x, y):
        return round(x + (y - x) * e, 3)

    def ln(d, w=1.5, k=ink, a=1):
        return path(d, 'none', k, w, a)

    def detail(d, w=1.2, k=ink, a=1):
        return ln(d, w, k, e * a)

    def xy(x, y):
        return (112 - x * 0.73, 191 + y * 0.73)

    def point(x, y, u, v):
        a, b = xy(x, y)
        return f'{mix(a, u)} {mix(b, v)} '

    def tween(source, dest, cmd):
        return ''.join((f + point(*s, *d) for f, s, d in zip(cmd, source, dest)))
    left = [(7, -209), (25, -156), (88, -76), (108, -52), (79, -46), (29, -48), (5, -58), (15, -108), (10, -166), (7, -209)]
    right = [(-3, -209), (-12, -170), (-56, -88), (-100, -55), (-72, -48), (-29, -56), (-4, -55), (-9, -85), (-9, -156), (-3, -209)]
    l = [(103, 46), (83, 96), (55, 131), (27, 150), (51, 151), (83, 149), (104, 145), (96, 110), (99, 74), (103, 46)]
    r = [(118, 38), (121, 69), (163, 128), (194, 146), (172, 147), (148, 144), (119, 142), (128, 107), (118, 62), (118, 38)]
    L = tween(left, l, 'MC  C  C  ').strip() + 'Z'
    T = tween(right, r, 'MC  C  C  ').strip() + 'Z'
    a = ''
    tip = (111, 20)
    a += ln('M' + point(3, -226, *tip) + 'L' + point(119, -46, 17, 163) + 'M' + point(3, -226, *tip) + 'L' + point(-100, -31, 203, 157), 1.25, ink, 0.66)
    lf = grad('#c4bfb5', B, chroma)
    rf = grad('#d6d3c8', '#fffdf6', chroma)
    a += path(L, lf, ink, 1.9) + path(T, rf, ink, 2.1)
    code = path('M99 117H207V158H99Z', B) + path('M152 117H207V151H152Z', V) + path('M152 117H174V133H152Z', Y)
    code += ln('M110 117H189M152 78V154M174 116V134H152M153 98H111M134 98V117', 2, D)
    a += '<defs><clipPath id="fabric">' + path(T, D) + '</clipPath></defs>' + group(code, f'clip-path="url(#fabric)" opacity="{reveal}"') + ln(T, 2)
    a += detail('M44 145Q76 125 99 63M60 144Q86 116 98 77M81 143Q93 117 98 89', 1, ink, 0.62)
    a += ln('M' + point(3, -237, *tip) + 'L' + point(-1, -30, 113, 166), 3.7)
    x, y = tip
    a += path('M' + point(4, -235, x, y) + 'C' + point(-16, -239, x + 20, y - 12) + point(-21, -230, x + 42, y + 16) + point(-48, -232, x + 67, y - 1) + 'C' + point(-25, -223, x + 39, y + 30) + point(-12, -230, x + 19, y + 6) + point(4, -226, x, y + 14) + 'Z', red)
    a += path('M' + point(95, -34, 15, 164) + 'C' + point(39, -23, 54, 170) + point(-45, -21, 150, 164) + point(-95, -31, 207, 156) + 'L' + point(-80, -4, 177, 179) + 'C' + point(-39, 3, 140, 188) + point(26, 3, 66, 188) + point(67, -2, 47, 181) + 'Z', ink)
    if time:
        glint = smooth((time - 5.3) / 1.82) * (1 - smooth((time - 8.97) / 2.46))
        a += ln('M' + point(90, -32, 21, 165) + 'C' + point(39, -22, 54, 170) + point(-45, -20, 150, 164) + point(-92, -29, 204, 157), 2.6, '#ffeaca', glint * 0.91)
        a += ln('M' + point(67, -2, 47, 181) + 'C' + point(26, 3, 66, 188) + point(-39, 3, 140, 188) + point(-80, -4, 177, 179), 1.9, '#24394d', glint * 0.75)
    a += detail('M32 170Q108 176 193 164', 2, p)
    a += detail('M23 185h44m87 0h52M50 191h108m-65 7h43', 1.7)
    return a

if __name__ == '__main__':
    folder = Path("frames")
    folder.mkdir(exist_ok=True)
    for frame in range(126, 336):
        t = frame / 24
        u = min(1, max(0, (t - 7.22) / 5.87))
        shape = art(u**3 * (10 + u * (-15 + 6 * u)), t)
        (folder / f"{frame}.svg").write_text(svg(shape))
