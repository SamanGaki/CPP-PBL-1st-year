"""Shared SVG helpers for the Ashen Hours art generator."""
import random, os

ROOT = os.path.join(os.path.dirname(__file__), "..", "..", "web", "assets")

def write(rel, svg):
    p = os.path.join(ROOT, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(svg)
    return len(svg)

def svg(w, h, defs, body):
    return f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" preserveAspectRatio="xMidYMid slice">\n<defs>{defs}</defs>\n{body}\n</svg>\n'

COMMON_DEFS = '''
<filter id="grain" x="0" y="0" width="100%" height="100%"><feTurbulence type="fractalNoise" baseFrequency=".85" numOctaves="2" seed="3"/><feColorMatrix values="0 0 0 0 1  0 0 0 0 1  0 0 0 0 1  0 0 0 .075 0"/></filter>
<filter id="blur2"><feGaussianBlur stdDeviation="2"/></filter>
<filter id="blur6" x="-30%" y="-30%" width="160%" height="160%"><feGaussianBlur stdDeviation="6"/></filter>
<filter id="blur14" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="14"/></filter>
<radialGradient id="vig" cx="50%" cy="48%" r="78%"><stop offset=".5" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity=".82"/></radialGradient>
<linearGradient id="shadeDown" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity=".0"/><stop offset="1" stop-color="#000" stop-opacity=".55"/></linearGradient>
<linearGradient id="shadeUp" x1="0" y1="1" x2="0" y2="0"><stop offset="0" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity=".6"/></linearGradient>
'''

def finish():
    return '''<rect width="1000" height="560" fill="url(#vig)"/>
<rect width="1000" height="560" filter="url(#grain)"/>'''

def glow(id_, color, op=0.55):
    return f'<radialGradient id="{id_}" cx="50%" cy="50%" r="50%"><stop offset="0" stop-color="{color}" stop-opacity="{op}"/><stop offset="1" stop-color="{color}" stop-opacity="0"/></radialGradient>'

def cone(id_, color, op=0.5):
    return f'<linearGradient id="{id_}" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="{color}" stop-opacity="{op}"/><stop offset="1" stop-color="{color}" stop-opacity="0"/></linearGradient>'

def lin(id_, stops, x2=0, y2=1):
    s = "".join(f'<stop offset="{o}" stop-color="{c}"/>' for o, c in stops)
    return f'<linearGradient id="{id_}" x1="0" y1="0" x2="{x2}" y2="{y2}">{s}</linearGradient>'

def flicker(values="1;.55;1;.8;1;.35;1", dur="3.7s", begin="0s"):
    return f'<animate attributeName="opacity" values="{values}" keyTimes="{";".join(f"{i/(len(values.split(";"))-1):.2f}" for i in range(len(values.split(";"))))}" dur="{dur}" begin="{begin}" repeatCount="indefinite"/>'

def pulse(lo=.3, hi=1, dur="2s", begin="0s"):
    return f'<animate attributeName="opacity" values="{hi};{lo};{hi}" dur="{dur}" begin="{begin}" repeatCount="indefinite"/>'

def rain(x, y, w, h, n=26, seed=1, color="#9fc4e8", op=.45, speed=(0.7, 1.3)):
    r = random.Random(seed); out = []
    for i in range(n):
        rx = x + r.random() * w; ln = 14 + r.random() * 26; d = r.uniform(*speed); b = r.random() * 2
        out.append(f'<line x1="{rx:.0f}" y1="{y-ln:.0f}" x2="{rx-ln*.18:.0f}" y2="{y:.0f}" stroke="{color}" stroke-width="1.1" opacity="{op}">'
                   f'<animateTransform attributeName="transform" type="translate" from="0 0" to="{-h*.1:.0f} {h+ln:.0f}" dur="{d:.2f}s" begin="-{b:.2f}s" repeatCount="indefinite"/></line>')
    return f'<g>{"".join(out)}</g>'

def droplets(x, y, w, h, n=14, seed=2, color="#bcd8f0"):
    r = random.Random(seed); out = []
    for i in range(n):
        out.append(f'<ellipse cx="{x+r.random()*w:.0f}" cy="{y+r.random()*h:.0f}" rx="1.3" ry="2.6" fill="{color}" opacity="{.15+r.random()*.3:.2f}"/>')
    # sliding drips
    for i in range(4):
        px = x + r.random() * w; d = 5 + r.random() * 4
        out.append(f'<path d="M{px:.0f} {y} v14" stroke="{color}" stroke-width="1.4" opacity=".35" stroke-linecap="round"><animateTransform attributeName="transform" type="translate" from="0 0" to="0 {h-14:.0f}" dur="{d:.1f}s" begin="-{r.random()*d:.1f}s" repeatCount="indefinite"/></path>')
    return "".join(out)

def dust(x, y, w, h, n=18, seed=5, color="#ffd9a0", op=.5):
    r = random.Random(seed); out = []
    for i in range(n):
        cx = x + r.random() * w; cy = y + r.random() * h; d = 8 + r.random() * 10; dx = r.uniform(-20, 20); dy = r.uniform(-30, 10)
        out.append(f'<circle cx="{cx:.0f}" cy="{cy:.0f}" r="{.7+r.random()*1.3:.1f}" fill="{color}" opacity="0"><animate attributeName="opacity" values="0;{op};0" dur="{d:.1f}s" begin="-{r.random()*d:.1f}s" repeatCount="indefinite"/>'
                   f'<animateTransform attributeName="transform" type="translate" values="0 0;{dx:.0f} {dy:.0f}" dur="{d:.1f}s" begin="-{r.random()*d:.1f}s" repeatCount="indefinite"/></circle>')
    return "".join(out)

def books(x, y, w, h, seed=1, palette=None):
    """Row of book spines in a shelf compartment."""
    r = random.Random(seed)
    pal = palette or ["#5a3a2a", "#3d4a3a", "#6b5030", "#2f3a52", "#703a3a", "#4a4030", "#27323a", "#7a6a4a"]
    out = []; cx = x
    while cx < x + w - 6:
        bw = r.randint(12, 22); bh = h * r.uniform(.68, .97)
        if cx + bw > x + w: bw = x + w - cx
        c = r.choice(pal)
        tilt = ''
        if r.random() < .04:
            tilt = f' transform="rotate({r.randint(8,16)} {cx+bw} {y+h})"'
        by = y + h - bh
        out.append(f'<g{tilt}><rect x="{cx}" y="{by:.0f}" width="{bw}" height="{bh:.0f}" fill="{c}"/><rect x="{cx}" y="{by+6:.0f}" width="{bw}" height="2" fill="#d4a353" opacity=".45"/></g>')
        cx += bw + r.choice([0, 0, 1])
    return "".join(out)

def floor_persp(y0=410, vx=500, vy=230, color_a="#11161d", color_b="#090c10", line="#ffffff", lop=.05, nlines=14, hlines=6):
    out = [f'<rect y="{y0}" width="1000" height="{560-y0}" fill="url(#floorG)"/>']
    for i in range(nlines + 1):
        bx = -400 + i * (1800 / nlines)
        t = (y0 - vy) / (560 - vy)
        tx = vx + (bx - vx) * t
        out.append(f'<line x1="{tx:.0f}" y1="{y0}" x2="{bx:.0f}" y2="560" stroke="{line}" stroke-opacity="{lop}" stroke-width="1"/>')
    for j in range(1, hlines + 1):
        yy = y0 + (560 - y0) * (j / hlines) ** 1.7
        out.append(f'<line x1="0" y1="{yy:.0f}" x2="1000" y2="{yy:.0f}" stroke="{line}" stroke-opacity="{lop}" stroke-width="1"/>')
    return "".join(out)

def person_shadow(cx, cy, rx, ry, op=.5):
    return f'<ellipse cx="{cx}" cy="{cy}" rx="{rx}" ry="{ry}" fill="#000" opacity="{op}" filter="url(#blur6)"/>'
