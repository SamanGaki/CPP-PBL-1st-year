from artlib import *
import random, math

# ============================================================ CAMPUS MAP
def building(cx, cy, w=160, h=110, wall="#2a3342", roof="#1a212c", accent="#d4a353", seed=1, lit=.35, tall=26, tower=False):
    r = random.Random(seed)
    x, y = cx - w / 2, cy - h / 2 + tall / 2
    o = [person_shadow(cx + 14, cy + h / 2 + 6, w * .6, 12, .55)]
    # front face + side face + roof (slight iso)
    o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h-tall}" fill="{wall}" stroke="#0a0e14" stroke-width="2"/>')
    o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h-tall}" fill="url(#shadeDown)" opacity=".5"/>')
    o.append(f'<polygon points="{x-6},{y} {x+w+6},{y} {x+w-8},{y-tall} {x+8},{y-tall}" fill="{roof}" stroke="#0a0e14" stroke-width="2"/>')
    o.append(f'<polygon points="{x+8},{y-tall} {x+w-8},{y-tall} {x+w-18},{y-tall-10} {x+18},{y-tall-10}" fill="#232d3b" opacity=".8"/>')
    o.append(f'<line x1="{x-6}" y1="{y}" x2="{x+w+6}" y2="{y}" stroke="{accent}" stroke-width="1.5" opacity=".5"/>')
    cols = int(w // 24); rows = 2
    for rr in range(rows):
        for c in range(cols):
            wx = x + 10 + c * ((w - 20) / cols); wy = y + 10 + rr * 26
            on = r.random() < lit
            col = "#ffc46b" if on else "#0a1018"
            o.append(f'<rect x="{wx:.0f}" y="{wy:.0f}" width="12" height="16" fill="{col}" stroke="#05080c"/>')
            if on:
                o.append(f'<rect x="{wx-3:.0f}" y="{wy-3:.0f}" width="18" height="22" fill="#ffc46b" opacity=".18" filter="url(#blur2)"/>')
    o.append(f'<rect x="{cx-9}" y="{y+h-tall-24}" width="18" height="24" fill="#0a0e14" stroke="{accent}" stroke-width="1.2"/>')
    if tower:
        o.append(f'<rect x="{cx+w/2-26}" y="{y-tall-44}" width="26" height="54" fill="{wall}" stroke="#0a0e14" stroke-width="2"/><polygon points="{cx+w/2-30},{y-tall-44} {cx+w/2+4},{y-tall-44} {cx+w/2-13},{y-tall-70}" fill="{roof}" stroke="#0a0e14" stroke-width="2"/><circle cx="{cx+w/2-13}" cy="{y-tall-28}" r="7" fill="#e8dcc0" opacity=".85"/>')
    return "".join(o)

def tree(x, y, s=1, seed=1):
    r = random.Random(seed)
    o = [f'<ellipse cx="{x+10*s}" cy="{y+14*s}" rx="{22*s}" ry="8" fill="#000" opacity=".4"/>', f'<rect x="{x-2*s}" y="{y-4*s}" width="{4*s}" height="{18*s}" fill="#1a120c"/>']
    for i in range(4):
        o.append(f'<circle cx="{x+r.uniform(-12,12)*s:.0f}" cy="{y+r.uniform(-18,-2)*s:.0f}" r="{r.uniform(11,17)*s:.0f}" fill="{r.choice(["#0e1d17","#10261c","#0b1812"])}"/>')
    o.append(f'<circle cx="{x-4*s}" cy="{y-16*s}" r="{8*s}" fill="#5ec2b7" opacity=".05"/>')
    return "".join(o)

def lamp(x, y, seed=1):
    d = 3 + (seed % 4)
    return (f'<g><circle cx="{x}" cy="{y}" r="46" fill="url(#lampG)" filter="url(#blur6)">{flicker("1;.92;1;.7;1;.95", f"{d+2}s", f"-{seed}s")}</circle>'
            f'<rect x="{x-1.5}" y="{y}" width="3" height="12" fill="#1a1410"/><circle cx="{x}" cy="{y}" r="3.2" fill="#ffe3a8"/></g>')

def campus():
    d = COMMON_DEFS + lin("groundG", [(0, "#0c1a16"), (1, "#070d10")], 1, 1) + glow("lampG", "#ffc46b", .6) + glow("fog", "#a8c4d8", .35) + \
        '<pattern id="grid" width="50" height="50" patternUnits="userSpaceOnUse"><path d="M50 0H0V50" fill="none" stroke="#5ec2b7" stroke-width=".6" opacity=".09"/></pattern>' \
        '<pattern id="lawn" width="14" height="14" patternUnits="userSpaceOnUse"><path d="M2 12 l2 -5 M8 10 l1 -4 M11 13 l2 -5" stroke="#1b3a2a" stroke-width="1" opacity=".5"/></pattern>'
    nodes = {"lab": (240, 190), "lib": (620, 134), "host": (780, 381), "prof": (420, 325), "sec": (180, 414)}
    b = ['<rect width="1000" height="560" fill="url(#groundG)"/><rect width="1000" height="560" fill="url(#lawn)"/><rect width="1000" height="560" fill="url(#grid)"/>']
    # paths (stone walkways)
    def path(a, c, bend=0):
        (x1, y1), (x2, y2) = nodes[a], nodes[c]
        mx, my = (x1 + x2) / 2 + bend, (y1 + y2) / 2 - bend * .6
        return f'<path d="M{x1} {y1} Q{mx} {my} {x2} {y2}" fill="none" stroke="#0a0f12" stroke-width="30" stroke-linecap="round"/><path d="M{x1} {y1} Q{mx} {my} {x2} {y2}" fill="none" stroke="#26303a" stroke-width="24" stroke-linecap="round"/><path d="M{x1} {y1} Q{mx} {my} {x2} {y2}" fill="none" stroke="#3a4756" stroke-width="1.6" stroke-dasharray="8 12" opacity=".7"/>'
    for a, c, bd in (("lab", "lib", -40), ("lab", "prof", 30), ("prof", "lib", 40), ("prof", "sec", -30), ("prof", "host", 30), ("sec", "lab", -50)):
        b.append(path(a, c, bd))
    # courtyard + fountain
    b.append('<ellipse cx="470" cy="226" rx="86" ry="52" fill="#18212b" stroke="#2c3a4a" stroke-width="3"/><ellipse cx="470" cy="226" rx="66" ry="38" fill="none" stroke="#0a0f14" stroke-width="2"/>'
             '<ellipse cx="470" cy="226" rx="30" ry="17" fill="#0e2a36" stroke="#5a7090" stroke-width="3"/><ellipse cx="470" cy="226" rx="30" ry="17" fill="#5ec2b7" opacity=".14"><animate attributeName="opacity" values=".14;.26;.14" dur="3s" repeatCount="indefinite"/></ellipse>'
             '<rect x="467" y="206" width="6" height="22" fill="#5a7090"/><circle cx="470" cy="204" r="4" fill="#8da0b8"/><ellipse cx="470" cy="226" rx="16" ry="8" fill="none" stroke="#cfe3f5" opacity=".35"><animate attributeName="rx" values="8;32;8" dur="3.4s" repeatCount="indefinite"/><animate attributeName="ry" values="4;18;4" dur="3.4s" repeatCount="indefinite"/><animate attributeName="opacity" values=".6;0;.6" dur="3.4s" repeatCount="indefinite"/></ellipse>')
    # parking lot
    b.append('<g><polygon points="560,452 700,452 722,520 540,520" fill="#12181f" stroke="#2c3a4a" stroke-width="2"/><g stroke="#8fa0b4" stroke-width="1.4" opacity=".4"><line x1="586" y1="456" x2="580" y2="516"/><line x1="620" y1="456" x2="618" y2="516"/><line x1="656" y1="456" x2="658" y2="516"/></g>'
             '<rect x="592" y="470" width="24" height="38" rx="5" fill="#1b2a3a" stroke="#0a0f14"/><rect x="596" y="476" width="16" height="10" fill="#0a1218"/><rect x="662" y="472" width="24" height="38" rx="5" fill="#3a1a1a" stroke="#0a0f14"/><rect x="666" y="478" width="16" height="10" fill="#0a1218"/><circle cx="668" cy="507" r="2.4" fill="#ff4a4a"/><circle cx="680" cy="507" r="2.4" fill="#ff4a4a"/></g>')
    # buildings
    b.append(building(*nodes["lab"], wall="#26354a", roof="#162131", seed=3, lit=.3, tower=True))
    b.append(building(*nodes["lib"], wall="#352a24", roof="#201814", accent="#ffc46b", seed=4, lit=.4))
    b.append(building(*nodes["host"], wall="#232c3b", roof="#141b26", seed=5, lit=.25))
    b.append(building(*nodes["prof"], wall="#382427", roof="#221418", accent="#6df0a0", seed=6, lit=.2))
    b.append(building(*nodes["sec"], wall="#1d2f32", roof="#102021", accent="#5ec2b7", seed=7, lit=.5, w=150, h=100))
    # security gate barrier & red light
    b.append('<g><rect x="96" y="372" width="60" height="5" fill="#d9534f"/><rect x="90" y="368" width="8" height="18" fill="#2a3340"/><circle cx="94" cy="366" r="5" fill="#ff4a4a">' + pulse(.1, 1, "1.3s") + '</circle></g>')
    # trees
    for i, (x, y, s) in enumerate(((60, 90, 1.2), (100, 250, 1.0), (330, 80, 1.1), (360, 430, 1), (500, 470, 1.2), (900, 120, 1.3), (880, 250, .9), (720, 260, 1), (940, 460, 1.2), (60, 500, 1), (300, 520, 1), (520, 100, .9), (700, 60, .9), (870, 520, 1))):
        b.append(tree(x, y, s, i + 1))
    # fence along bottom and right
    b.append('<g stroke="#2c3a4a" stroke-width="2" opacity=".8"><path d="M8 548 H992 M8 12 H992"/>' + "".join(f'<line x1="{x}" y1="540" x2="{x}" y2="552"/>' for x in range(10, 1000, 22)) + "".join(f'<line x1="{x}" y1="8" x2="{x}" y2="20"/>' for x in range(10, 1000, 22)) + '</g>')
    # lamps
    for i, (x, y) in enumerate(((330, 250), (520, 150), (600, 330), (300, 360), (700, 300), (210, 300), (440, 400), (780, 280))):
        b.append(lamp(x, y, i + 1))
    # fog layers
    b.append('<g opacity=".8"><ellipse cx="300" cy="300" rx="320" ry="60" fill="url(#fog)" filter="url(#blur14)"><animate attributeName="cx" values="260;380;260" dur="26s" repeatCount="indefinite"/></ellipse><ellipse cx="760" cy="200" rx="300" ry="50" fill="url(#fog)" filter="url(#blur14)" opacity=".7"><animate attributeName="cx" values="820;680;820" dur="30s" repeatCount="indefinite"/></ellipse><ellipse cx="520" cy="470" rx="360" ry="46" fill="url(#fog)" filter="url(#blur14)" opacity=".6"><animate attributeName="cx" values="480;580;480" dur="34s" repeatCount="indefinite"/></ellipse></g>')
    b.append(rain(0, 0, 1000, 560, 70, 77, "#9fc4e8", .28, (0.6, 1.0)))
    # frame: corner marks, compass, legend ticks
    b.append('<g stroke="#5ec2b7" stroke-width="2" fill="none" opacity=".55"><path d="M16 40 V16 H40 M960 16 H984 V40 M16 520 V544 H40 M984 520 V544 H960"/></g>'
             '<g transform="translate(936 78)" opacity=".75"><circle r="26" fill="#0a0f14" fill-opacity=".6" stroke="#5ec2b7" stroke-width="1.5"/><path d="M0 -22 L5 0 L0 22 L-5 0Z" fill="#d4a353"/><path d="M0 -22 L5 0 L-5 0Z" fill="#d9534f"/><circle r="2.5" fill="#0a0f14"/><path d="M-22 0 H-14 M14 0 H22" stroke="#5ec2b7"/></g>'
             '<g opacity=".5" fill="#5ec2b7"><rect x="30" y="528" width="60" height="3"/><rect x="30" y="524" width="2" height="11"/><rect x="60" y="526" width="2" height="7"/><rect x="88" y="524" width="2" height="11"/></g>')
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

# ============================================================ MENU KEY ART
def menu_bg():
    W, H = 1600, 900
    d = COMMON_DEFS.replace('width="100%" height="100%"', 'width="100%" height="100%"') + \
        '<linearGradient id="sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#04060b"/><stop offset=".55" stop-color="#101a2c"/><stop offset="1" stop-color="#1b2a3e"/></linearGradient>' \
        '<linearGradient id="ground" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#0c131c"/><stop offset="1" stop-color="#04070a"/></linearGradient>' \
        + glow("moonG", "#cfe0ff", .55) + glow("winG", "#ffb64d", .8) + glow("lampG", "#ffc46b", .55) + \
        '<linearGradient id="refl" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1b2a3e" stop-opacity=".5"/><stop offset="1" stop-color="#1b2a3e" stop-opacity="0"/></linearGradient>' \
        '<filter id="cloud" x="-20%" y="-50%" width="140%" height="200%"><feTurbulence type="fractalNoise" baseFrequency=".006 .02" numOctaves="3" seed="4"/><feColorMatrix values="0 0 0 0 .55  0 0 0 0 .65  0 0 0 0 .85  0 0 0 1.4 -.45"/><feComposite in2="SourceGraphic" operator="in"/></filter>'
    b = [f'<rect width="{W}" height="{H}" fill="url(#sky)"/>']
    # stars
    r = random.Random(3)
    b.append("".join(f'<circle cx="{r.randint(0,W)}" cy="{r.randint(0,300)}" r="{r.random()*1.1+.3:.1f}" fill="#dbe9ff" opacity="{r.random()*.5+.1:.2f}"/>' for _ in range(90)))
    # moon
    b.append('<circle cx="560" cy="200" r="200" fill="url(#moonG)"/><circle cx="560" cy="200" r="62" fill="#e8f0ff"/><circle cx="540" cy="186" r="12" fill="#c5d4ee"/><circle cx="582" cy="220" r="16" fill="#cbd9f0"/><circle cx="574" cy="170" r="7" fill="#d2deef"/>')
    # clouds (turbulence) drifting
    b.append(f'<g><rect x="-200" y="-20" width="{W+400}" height="440" fill="#fff" filter="url(#cloud)" opacity=".55"><animate attributeName="x" values="-200;-100;-200" dur="60s" repeatCount="indefinite"/></rect></g>')
    b.append('<ellipse cx="560" cy="210" rx="420" ry="70" fill="#050810" opacity=".55" filter="url(#blur14)"/><ellipse cx="1180" cy="150" rx="500" ry="80" fill="#050810" opacity=".6" filter="url(#blur14)"/>')
    # lightning flash overlay
    b.append(f'<rect width="{W}" height="{H}" fill="#b6ccff" opacity="0"><animate attributeName="opacity" values="0;0;0;.0;.35;0;.2;0;0;0;0;0" keyTimes="0;.5;.6;.62;.63;.65;.66;.7;.8;.9;.95;1" dur="11s" repeatCount="indefinite"/></rect>')
    b.append('<path d="M1210 0 L1186 120 L1214 126 L1176 260 L1204 266 L1150 400" stroke="#e6efff" stroke-width="3" fill="none" opacity="0" filter="url(#blur2)"><animate attributeName="opacity" values="0;0;0;1;0;.6;0;0" keyTimes="0;.6;.62;.63;.65;.66;.7;1" dur="11s" repeatCount="indefinite"/></path>')
    # distant hills / skyline
    b.append(f'<path d="M0 560 L120 520 L260 548 L420 500 L600 540 L820 505 L1040 545 L1260 500 L1440 535 L{W} 515 V700 H0Z" fill="#080d14"/>')
    # main building silhouette (wings + clock tower), centre-left
    bld = ['<g fill="#060a10" stroke="#0b121c" stroke-width="2">']
    bld.append('<rect x="180" y="500" width="780" height="190"/>')                      # main block
    bld.append('<rect x="230" y="450" width="260" height="60"/><polygon points="230,450 360,402 490,450"/>')   # left gable
    bld.append('<rect x="700" y="470" width="220" height="40"/><polygon points="700,470 810,432 920,470"/>')   # right gable
    bld.append('<rect x="520" y="300" width="130" height="400"/><polygon points="508,300 585,214 662,300"/><polygon points="570,214 585,80 600,214"/>')  # clock tower+spire
    bld.append('<rect x="500" y="296" width="170" height="10"/><rect x="170" y="494" width="800" height="10"/>')
    for x in (200, 470, 700, 930): bld.append(f'<rect x="{x}" y="440" width="14" height="64"/><polygon points="{x-2},440 {x+7},418 {x+16},440"/>')
    bld.append('</g>')
    b.append("".join(bld))
    # gothic windows
    wins = []
    for row, y in enumerate((530, 590, 640)):
        for i in range(14):
            x = 205 + i * 54
            if 505 < x < 665: continue
            lit = (row, i) in ((0, 3), (1, 9), (2, 6), (1, 12)) and True
            wins.append(f'<path d="M{x} {y+34} V{y+10} Q{x+9} {y-8} {x+18} {y+10} V{y+34}Z" fill="{"#ffb64d" if lit else "#0c1522"}" opacity="{.55 if lit else 1}"/>')
    b.append("".join(wins))
    # the lab window (3rd floor left gable) pulsing
    b.append('<g><circle cx="360" cy="465" r="110" fill="url(#winG)" filter="url(#blur6)">' + pulse(.35, .95, "2.8s") + '</circle>'
             '<path d="M338 482 V446 Q360 408 382 446 V482Z" fill="#ffc46b"><animate attributeName="opacity" values="1;.7;1;.85;1" dur="2.8s" repeatCount="indefinite"/></path><path d="M360 424 V482 M338 458 H382" stroke="#4a2a08" stroke-width="3"/>'
             '<path d="M348 482 L330 540 L400 540 L372 482Z" fill="#ffb64d" opacity=".12"/></g>')
    # clock face
    b.append('<g><circle cx="585" cy="350" r="34" fill="#e8dcc0" opacity=".75"/><circle cx="585" cy="350" r="34" fill="none" stroke="#2a1f10" stroke-width="3"/><path d="M585 350 V326 M585 350 L600 358" stroke="#1a1208" stroke-width="3" stroke-linecap="round"/><circle cx="585" cy="350" r="52" fill="#ffd9a0" opacity=".12" filter="url(#blur6)"/></g>')
    # ground, wet courtyard + reflections
    b.append(f'<rect y="690" width="{W}" height="{H-690}" fill="url(#ground)"/>')
    b.append('<rect y="690" width="1600" height="210" fill="url(#shadeDown)" opacity=".6"/>')
    b.append('<g><ellipse cx="365" cy="760" rx="60" ry="9" fill="#ffb64d" opacity=".35" filter="url(#blur6)">' + pulse(.15, .4, "2.8s") + '</ellipse><ellipse cx="585" cy="800" rx="90" ry="10" fill="#cfe0ff" opacity=".2" filter="url(#blur6)"/></g>')
    # path & puddles
    b.append('<polygon points="520,690 650,690 820,900 360,900" fill="#0d151f" opacity=".85"/><g fill="#9fc4e8" opacity=".12"><ellipse cx="480" cy="800" rx="90" ry="9"/><ellipse cx="720" cy="840" rx="110" ry="10"/><ellipse cx="900" cy="780" rx="70" ry="7"/></g>')
    b.append('<g stroke="#9fc4e8" fill="none" opacity=".35">' + "".join(f'<ellipse cx="{x}" cy="{y}" rx="2" ry="1"><animate attributeName="rx" values="1;16;1" dur="{d_}s" begin="-{o}s" repeatCount="indefinite"/><animate attributeName="ry" values=".5;5;.5" dur="{d_}s" begin="-{o}s" repeatCount="indefinite"/><animate attributeName="opacity" values=".8;0;.8" dur="{d_}s" begin="-{o}s" repeatCount="indefinite"/></ellipse>' for x, y, d_, o in ((470, 800, 1.6, .2), (520, 810, 2.0, .8), (720, 840, 1.4, .1), (760, 850, 1.8, 1.1), (900, 780, 1.7, .5), (640, 880, 1.5, .3))) + '</g>')
    # bare trees
    def btree(x, y, s, seed):
        rr = random.Random(seed); o = []
        def br(x1, y1, ang, ln, wd, dep):
            if dep == 0 or ln < 6: return
            x2 = x1 + math.cos(ang) * ln; y2 = y1 - math.sin(ang) * ln
            o.append(f'<line x1="{x1:.0f}" y1="{y1:.0f}" x2="{x2:.0f}" y2="{y2:.0f}" stroke="#04060a" stroke-width="{wd:.1f}" stroke-linecap="round"/>')
            br(x2, y2, ang + rr.uniform(.25, .6), ln * .74, wd * .68, dep - 1); br(x2, y2, ang - rr.uniform(.25, .6), ln * .74, wd * .68, dep - 1)
        br(x, y, math.pi / 2, 120 * s, 9 * s, 6)
        return f'<g>{"".join(o)}</g>'
    b.append(btree(110, 730, 1.3, 1) + btree(1180, 740, 1.5, 2) + btree(1420, 720, 1.2, 3) + btree(60, 780, .9, 4))
    # fence + gate lamps
    b.append('<g stroke="#05080c" stroke-width="3" opacity=".95"><path d="M0 760 H1600"/>' + "".join(f'<path d="M{x} 744 V780 M{x-4} 746 L{x} 738 L{x+4} 746"/>' for x in range(10, 1600, 26)) + '</g>')
    for i, x in enumerate((300, 840, 1010)):
        b.append(f'<g><line x1="{x}" y1="640" x2="{x}" y2="770" stroke="#05080c" stroke-width="5"/><circle cx="{x}" cy="640" r="70" fill="url(#lampG)" filter="url(#blur6)">{flicker("1;.9;1;.6;1;.95", f"{4+i}s", f"-{i}s")}</circle><circle cx="{x}" cy="640" r="5" fill="#ffe3a8"/></g>')
    # fog and rain
    b.append('<g opacity=".85"><ellipse cx="400" cy="720" rx="620" ry="60" fill="#a8c4d8" opacity=".12" filter="url(#blur14)"><animate attributeName="cx" values="300;560;300" dur="40s" repeatCount="indefinite"/></ellipse><ellipse cx="1100" cy="760" rx="620" ry="70" fill="#a8c4d8" opacity=".12" filter="url(#blur14)"><animate attributeName="cx" values="1200;900;1200" dur="46s" repeatCount="indefinite"/></ellipse></g>')
    b.append(rain(0, 0, 1700, 900, 85, 9, "#b6d2ee", .32, (.55, .9)))
    b.append(f'<rect width="{W}" height="{H}" fill="url(#vig)"/><rect width="{W}" height="{H}" filter="url(#grain)"/>')
    return svg(W, H, d, "".join(b))

# ============================================================ VICTIM POLAROID
def victim():
    d = '''<linearGradient id="ph" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#2d3b4a"/><stop offset="1" stop-color="#0b0f15"/></linearGradient>
<radialGradient id="flash" cx="50%" cy="38%" r="60%"><stop offset="0" stop-color="#ffe9c0" stop-opacity=".45"/><stop offset="1" stop-color="#ffe9c0" stop-opacity="0"/></radialGradient>
<linearGradient id="coat" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#cfd6de"/><stop offset="1" stop-color="#6e7a89"/></linearGradient>
<linearGradient id="paper" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#f1ead8"/><stop offset="1" stop-color="#cfc6ae"/></linearGradient>
<filter id="grain" x="0" y="0" width="100%" height="100%"><feTurbulence type="fractalNoise" baseFrequency=".9" numOctaves="2" seed="5"/><feColorMatrix values="0 0 0 0 1  0 0 0 0 1  0 0 0 0 1  0 0 0 .22 0"/></filter>
<filter id="sh"><feGaussianBlur stdDeviation="3"/></filter><clipPath id="ph1"><rect x="16" y="16" width="168" height="170"/></clipPath>
<filter id="desat"><feColorMatrix type="saturate" values=".35"/></filter>'''
    b = ('<g transform="rotate(-3 100 120)"><rect x="8" y="12" width="190" height="226" fill="#000" opacity=".5" filter="url(#sh)"/>'
         '<rect x="6" y="6" width="188" height="228" fill="url(#paper)"/><rect x="6" y="6" width="188" height="228" filter="url(#grain)" opacity=".5"/>'
         '<g clip-path="url(#ph1)" filter="url(#desat)"><rect x="16" y="16" width="168" height="170" fill="url(#ph)"/>'
         '<rect x="22" y="22" width="60" height="110" fill="#1a2733" opacity=".7"/><rect x="26" y="30" width="52" height="40" fill="#e6edf5" opacity=".18"/><path d="M130 20 h40 v14 h-40z" fill="#0a0f15"/>'
         '<path d="M26 186 C32 150 62 140 100 140 C138 140 168 150 174 186Z" fill="url(#coat)"/><path d="M82 142 L100 176 L118 142 L108 140 L100 156 L92 140Z" fill="#26303f"/><path d="M92 142 L100 168 L108 142Z" fill="#d6dde6"/><path d="M100 140 L100 186" stroke="#7a8696" stroke-width="1" opacity=".6"/>'
         '<rect x="86" y="118" width="28" height="28" rx="8" fill="#b88e72"/>'
         '<ellipse cx="100" cy="92" rx="30" ry="36" fill="#d0a487"/><path d="M70 92 C66 56 88 48 102 48 C122 48 136 60 130 94 C126 76 118 68 100 68 C86 68 76 76 70 92Z" fill="#9aa3b0"/><path d="M70 90 C68 100 70 106 72 110 L76 96Z M130 90 C132 100 130 106 128 110 L124 96Z" fill="#8a94a2"/>'
         '<rect x="76" y="88" width="20" height="13" rx="3" fill="none" stroke="#2a3340" stroke-width="2"/><rect x="104" y="88" width="20" height="13" rx="3" fill="none" stroke="#2a3340" stroke-width="2"/><line x1="96" y1="94" x2="104" y2="94" stroke="#2a3340" stroke-width="2"/>'
         '<circle cx="86" cy="94" r="2.2" fill="#14181f"/><circle cx="114" cy="94" r="2.2" fill="#14181f"/><path d="M82 84 L94 86 M118 84 L106 86" stroke="#6f7886" stroke-width="2"/><path d="M92 114 Q100 118 108 114" fill="none" stroke="#7a4a40" stroke-width="2"/>'
         '<path d="M70 104 Q70 128 100 134 Q130 128 130 104 Q124 122 100 126 Q76 122 70 104Z" fill="#14181f" opacity=".14"/>'
         '<rect x="38" y="160" width="26" height="14" rx="2" fill="#0f1620" stroke="#d4a353" stroke-width="1"/><rect x="41" y="163" width="8" height="8" fill="#5ec2b7" opacity=".7"/>'
         '<rect x="16" y="16" width="168" height="170" fill="url(#flash)"/><ellipse cx="100" cy="110" rx="70" ry="80" fill="#000" opacity="0"/></g>'
         '<rect x="16" y="16" width="168" height="170" fill="#000" opacity=".1" filter="url(#grain)"/><rect x="16" y="16" width="168" height="170" fill="none" stroke="#00000040"/>'
         '<g transform="rotate(-1 100 212)" fill="none" stroke="#2a2a3a" stroke-width="2.4" stroke-linecap="round" opacity=".75"><path d="M36 212 q14 -10 22 0 t24 0 t26 0 t30 0"/></g>'
         '<g transform="translate(168 36) rotate(32)"><rect x="-44" y="-9" width="96" height="18" fill="#c8302d" opacity=".92"/><rect x="-44" y="-9" width="96" height="18" filter="url(#grain)" opacity=".5"/><path d="M-30 -5 l8 10 m0 -10 l-8 10 M-8 -5 l8 10 m0 -10 l-8 10 M14 -5 l8 10 m0 -10 l-8 10 M36 -5 l8 10 m0 -10 l-8 10" stroke="#f1d6d2" stroke-width="1.6" opacity=".7"/></g>'
         '<g stroke="#c8302d" stroke-width="5" stroke-linecap="round" opacity=".8"><path d="M146 150 L172 176"/><path d="M172 150 L146 176"/></g>'
         '<g transform="translate(18 22) rotate(-34)"><rect x="-4" y="-8" width="40" height="14" fill="#d9cfa4" opacity=".75"/></g></g>')
    return f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 200 240"><defs>{d}</defs>{b}</svg>\n'

if __name__ == "__main__":
    print("campus", write("map/campus.svg", campus()))
    print("menu", write("ui/menu_bg.svg", menu_bg()))
    print("victim", write("ui/briefing_victim.svg", victim()))
