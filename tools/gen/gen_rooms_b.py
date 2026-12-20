from artlib import *

def floor_planks(y0=410, base="#2a1c14", dark="#0d0806", line="#000", lop=.45):
    out = [f'<rect y="{y0}" width="1000" height="{560-y0}" fill="url(#floorG)"/>']
    vx, vy = 500, 230
    t = (y0 - vy) / (560 - vy)
    for i in range(0, 22):
        bx = -500 + i * 100
        tx = vx + (bx - vx) * t
        out.append(f'<line x1="{tx:.0f}" y1="{y0}" x2="{bx}" y2="560" stroke="{line}" stroke-opacity="{lop}" stroke-width="1.5"/>')
    for j, yy in enumerate((418, 430, 446, 468, 498, 536)):
        out.append(f'<line x1="0" y1="{yy}" x2="1000" y2="{yy}" stroke="{line}" stroke-opacity=".22"/>')
    return "".join(out)

# ============================================================ LIBRARY
def library():
    d = COMMON_DEFS + lin("wallG", [(0, "#17120f"), (1, "#271c15")]) + lin("floorG", [(0, "#2b1d14"), (1, "#0c0806")]) + \
        glow("lampG", "#ffb64d", .6) + glow("moonG", "#9fc4ff", .35) + cone("coneL", "#ffb64d", .5) + cone("coneM", "#a8c8ff", .35) + \
        lin("shelf", [(0, "#3a2a1e"), (1, "#1c130d")], 1, 0) + lin("wood", [(0, "#5a3f2c"), (1, "#2c1d14")]) + lin("crt", [(0, "#133a3a"), (1, "#0a1c1e")]) + \
        '<pattern id="wallpaper" width="48" height="48" patternUnits="userSpaceOnUse"><rect width="48" height="48" fill="none"/><path d="M24 4 l8 10 l-8 10 l-8 -10z" fill="#d4a353" opacity=".05"/><path d="M0 28 q12 -8 24 0 t24 0" stroke="#d4a353" stroke-width="1" fill="none" opacity=".05"/></pattern>'
    b = ['<rect width="1000" height="410" fill="url(#wallG)"/><rect width="1000" height="410" fill="url(#wallpaper)"/>']
    b.append(floor_planks())
    # rug
    b.append('<polygon points="120,500 520,500 600,552 40,552" fill="#3a1a1a"/><polygon points="140,506 500,506 566,546 76,546" fill="none" stroke="#d4a353" stroke-width="2" opacity=".4"/><polygon points="180,514 460,514 520,540 120,540" fill="none" stroke="#d4a353" stroke-width="1" opacity=".25"/>')
    b.append('<rect y="404" width="1000" height="10" fill="#120c08"/><rect y="404" width="1000" height="2" fill="#d4a353" opacity=".18"/>')
    # ceiling beams + chandelier
    b.append('<rect width="1000" height="34" fill="#0b0705"/><g fill="#1b120c"><rect x="0" y="22" width="1000" height="12"/><rect x="180" y="0" width="22" height="34"/><rect x="560" y="0" width="22" height="34"/><rect x="900" y="0" width="22" height="34"/></g>')
    # tall bookshelves
    for (x, w, seed) in ((50, 270, 11), (370, 230, 12)):
        b.append(f'<g><rect x="{x-12}" y="48" width="{w+24}" height="364" fill="#150e09"/><rect x="{x}" y="60" width="{w}" height="350" fill="url(#shelf)" stroke="#47382e" stroke-width="3"/>')
        for k, yy in enumerate((60, 150, 240, 330)):
            b.append(books(x + 6, yy + 8, w - 12, 76, seed + k))
            b.append(f'<rect x="{x}" y="{yy+84}" width="{w}" height="8" fill="#3d2d20"/><rect x="{x}" y="{yy+84}" width="{w}" height="2" fill="#fff" opacity=".08"/>')
        b.append(f'<rect x="{x-12}" y="44" width="{w+24}" height="14" fill="#33241a"/><rect x="{x+w//2-12}" y="48" width="24" height="8" fill="#d4a353" opacity=".5"/></g>')
    b.append('<rect x="50" y="60" width="270" height="350" fill="url(#shadeDown)" opacity=".5"/><rect x="370" y="60" width="230" height="350" fill="url(#shadeDown)" opacity=".5"/>')
    # ladder
    b.append('<g stroke="#5a3f2c" stroke-width="5"><line x1="326" y1="70" x2="352" y2="404"/><line x1="345" y1="70" x2="371" y2="404"/></g><g stroke="#5a3f2c" stroke-width="4"><line x1="327" y1="130" x2="347" y2="130"/><line x1="333" y1="210" x2="355" y2="210"/><line x1="340" y1="290" x2="362" y2="290"/></g>')
    # arched moon window
    b.append('<g><path d="M690 112 V50 Q750 -20 810 50 V112Z" fill="#06101a" stroke="#4a3a2c" stroke-width="7"/>'
             '<circle cx="760" cy="60" r="18" fill="#dbe9ff" opacity=".8" filter="url(#blur2)"/><circle cx="760" cy="60" r="40" fill="#9fc4ff" opacity=".18" filter="url(#blur6)"/>'
             f'<svg x="696" y="14" width="108" height="98" viewBox="696 14 108 98" overflow="hidden">{rain(696,14,108,98,14,21,"#a7cdef",.5)}{droplets(696,14,108,98,10,3)}</svg>'
             '<line x1="750" y1="20" x2="750" y2="112" stroke="#4a3a2c" stroke-width="5"/><line x1="690" y1="72" x2="810" y2="72" stroke="#4a3a2c" stroke-width="4"/>'
             '<polygon points="700,112 800,112 880,410 640,410" fill="url(#coneM)" opacity=".18"/></g>')
    # microfilm desk (660..860 x123..247): tall carrel
    b.append('<g>' + person_shadow(765, 412, 130, 10, .55) +
             '<rect x="640" y="248" width="250" height="16" fill="url(#wood)" stroke="#7a5a40" stroke-width="2"/><rect x="650" y="264" width="12" height="146" fill="#1c130d"/><rect x="868" y="264" width="12" height="146" fill="#1c130d"/>'
             '<rect x="662" y="300" width="204" height="52" fill="#150e09" stroke="#3a2a1e"/><rect x="740" y="316" width="50" height="6" fill="#8f7040"/>'
             '<rect x="660" y="124" width="200" height="124" rx="6" fill="#1b2330" stroke="#5ec2b7" stroke-width="2.5"/><rect x="660" y="124" width="200" height="124" rx="6" fill="url(#shadeDown)" opacity=".4"/>'
             '<rect x="684" y="140" width="150" height="84" fill="url(#crt)" stroke="#0a1618"/><rect x="684" y="140" width="150" height="84" fill="#5ec2b7" opacity=".12"><animate attributeName="opacity" values=".12;.22;.1;.2;.12" dur="3.1s" repeatCount="indefinite"/></rect>'
             '<g stroke="#5ec2b7" stroke-width="2" opacity=".85"><line x1="705" y1="168" x2="815" y2="168"/><line x1="705" y1="186" x2="790" y2="186"/><line x1="705" y1="204" x2="805" y2="204"/></g>'
             '<rect x="684" y="140" width="150" height="3" fill="#bff7ef" opacity=".25"><animate attributeName="y" values="140;221;140" dur="4.5s" repeatCount="indefinite"/></rect>'
             '<rect x="690" y="230" width="46" height="6" rx="2" fill="#0a1217"/><circle cx="760" cy="233" r="3" fill="#d4a353"><animate attributeName="opacity" values="1;.2;1" dur="1.8s" repeatCount="indefinite"/></circle>'
             '<ellipse cx="760" cy="180" rx="150" ry="70" fill="#5ec2b7" opacity=".1" filter="url(#blur14)"/>'
             '<rect x="800" y="238" width="44" height="10" fill="#2a3544"/><rect x="822" y="228" width="26" height="12" rx="2" fill="#1b2430" stroke="#475970"/><circle cx="835" cy="234" r="1.6" fill="#d9534f"/>'
             '<path d="M660 240 C640 262 624 276 618 300" stroke="#0a0705" stroke-width="3" fill="none"/>'
             '<rect x="840" y="234" width="30" height="14" fill="#c9b27e" opacity=".7"/></g>')
    # night drop box
    b.append('<g><rect x="910" y="290" width="76" height="120" fill="#18130f" stroke="#d4a353" stroke-width="2"/><rect x="926" y="318" width="44" height="12" fill="#050403" stroke="#d4a353"/><rect x="934" y="344" width="28" height="6" fill="#d4a353" opacity=".5"/></g>')
    # checkout desk (160..400 x 270..405)
    b.append('<g>' + person_shadow(280, 410, 150, 12, .6) +
             '<rect x="150" y="296" width="260" height="112" fill="#2e2018" stroke="#6b5040" stroke-width="2.5"/><rect x="150" y="288" width="260" height="14" fill="url(#wood)" stroke="#8a6a50"/><rect x="150" y="288" width="260" height="2" fill="#fff" opacity=".12"/>'
             '<path d="M170 312 h80 v82 h-80z M270 312 h120 v82 h-120z" fill="none" stroke="#150e09" stroke-width="3"/><rect x="204" y="344" width="14" height="4" fill="#d4a353"/><rect x="322" y="344" width="14" height="4" fill="#d4a353"/>'
             '<ellipse cx="258" cy="294" rx="64" ry="38" fill="url(#lampG)" filter="url(#blur6)">' + flicker("1;.85;1;.92;1", "6s") + '</ellipse>'
             '<rect x="238" y="262" width="4" height="26" fill="#1a3a2a"/><path d="M212 270 Q240 244 270 270 L270 276 L212 276Z" fill="#14543a" stroke="#d4a353" stroke-width="1.4"/><rect x="214" y="276" width="56" height="2" fill="#ffd28a"/>'
             '<polygon points="215,278 270,278 330,400 160,400" fill="url(#coneL)" opacity=".33"/>'
             '<rect x="296" y="274" width="60" height="16" fill="#e9e0c8" transform="rotate(-3 296 274)"/><rect x="300" y="268" width="48" height="12" fill="#d8cfb4" transform="rotate(2 300 268)"/><rect x="172" y="272" width="34" height="18" fill="#6b2a2a"/><rect x="174" y="266" width="30" height="8" fill="#2f4a3a"/>'
             '<rect x="210" y="272" width="90" height="12" fill="#d4a353" opacity=".85"/><rect x="214" y="274" width="82" height="2" fill="#fff" opacity=".4"/><circle cx="378" cy="286" r="6" fill="#8f6743"/><circle cx="378" cy="283" r="4" fill="#2a1408"/></g>')
    # chair
    b.append('<g><rect x="108" y="330" width="34" height="78" rx="6" fill="#1b1008"/><rect x="100" y="320" width="14" height="60" rx="5" fill="#2a1a10"/></g>')
    # book return cart (480..660 x305..430)
    b.append('<g>' + person_shadow(570, 440, 100, 9, .55) +
             '<rect x="484" y="312" width="172" height="102" rx="4" fill="#1b2430" stroke="#64748b" stroke-width="2.5"/><rect x="484" y="312" width="172" height="8" fill="#3d4d62"/>'
             '<rect x="490" y="362" width="160" height="5" fill="#334155"/><g>' + books(494, 322, 150, 40, 55) + books(494, 370, 150, 40, 66, ["#3d4a3a", "#2f3a52", "#703a3a", "#c9b27e"]) + '</g>'
             '<rect x="510" y="320" width="55" height="36" fill="#e2e8f0" opacity=".92" transform="rotate(-4 510 320)"/><rect x="518" y="326" width="30" height="3" fill="#8a97a8" transform="rotate(-4 518 326)"/>'
             '<circle cx="500" cy="428" r="8" fill="#0d0907" stroke="#475569" stroke-width="2"/><circle cx="640" cy="428" r="8" fill="#0d0907" stroke="#475569" stroke-width="2"/><rect x="490" y="414" width="6" height="14" fill="#475569"/><rect x="644" y="414" width="6" height="14" fill="#475569"/></g>')
    # hanging lamp / globe & clock
    b.append('<g><circle cx="620" cy="30" r="0" /><line x1="500" y1="34" x2="500" y2="70" stroke="#d4a353" opacity=".6"/><path d="M482 70 h36 l-8 14 h-20z" fill="#5a3f1c" stroke="#d4a353"/><ellipse cx="500" cy="92" rx="50" ry="26" fill="url(#lampG)" filter="url(#blur6)">' + flicker("1;.7;1;.85;.5;1", "5.5s", "-2s") + '</ellipse></g>')
    b.append(dust(60, 60, 600, 350, 34, 14, "#ffd9a0", .55))
    # mist on floor
    b.append('<ellipse cx="500" cy="500" rx="520" ry="40" fill="#9fb69a" opacity=".07" filter="url(#blur14)"><animate attributeName="cx" values="480;520;480" dur="14s" repeatCount="indefinite"/></ellipse>')
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

# ============================================================ HOSTEL
def hostel():
    d = COMMON_DEFS + lin("wallG", [(0, "#10161f"), (1, "#1a2331")]) + lin("floorG", [(0, "#1a2029"), (1, "#080a0e")]) + \
        glow("lampG", "#ffc46b", .7) + glow("moonG", "#9fc4ff", .4) + cone("coneL", "#ffc46b", .55) + cone("coneM", "#9fc4ff", .3) + \
        lin("wood", [(0, "#4a382c"), (1, "#271c15")]) + \
        '<pattern id="wp" width="30" height="400" patternUnits="userSpaceOnUse"><rect width="30" height="400" fill="none"/><rect width="2" height="400" fill="#fff" opacity=".035"/></pattern>' \
        '<pattern id="lino" width="60" height="30" patternUnits="userSpaceOnUse"><rect width="60" height="30" fill="#1c232d"/><rect width="30" height="30" fill="#161c25"/><rect y="0" width="60" height="30" fill="none" stroke="#000" stroke-opacity=".3"/></pattern>'
    b = ['<rect width="1000" height="410" fill="url(#wallG)"/><rect width="1000" height="410" fill="url(#wp)"/>']
    b.append('<rect y="410" width="1000" height="150" fill="url(#floorG)"/>' + floor_persp(410, line="#8fb4d6", lop=.04, nlines=12)[len('<rect y="410" width="1000" height="150" fill="url(#floorG)"/>'):])
    b.append('<rect y="404" width="1000" height="9" fill="#0a0d12"/><rect y="404" width="1000" height="2" fill="#5a6e86" opacity=".3"/>')
    # peeling plaster / stains
    b.append('<g opacity=".5"><ellipse cx="90" cy="60" rx="70" ry="28" fill="#0a0e14" filter="url(#blur14)"/><ellipse cx="920" cy="320" rx="60" ry="80" fill="#0a0e14" filter="url(#blur14)"/><path d="M30 20 q20 30 8 60 M60 20 q-10 30 4 52" stroke="#2b3a4c" stroke-width="1.5" fill="none" opacity=".6"/></g>')
    # bunk bed far left
    b.append('<g><rect x="14" y="120" width="104" height="290" fill="#0e1218"/><rect x="18" y="130" width="8" height="280" fill="#2a3340"/><rect x="108" y="130" width="8" height="280" fill="#2a3340"/><rect x="18" y="170" width="98" height="30" fill="#2c3a4e"/><rect x="18" y="168" width="98" height="6" fill="#3a4a60"/><rect x="18" y="300" width="98" height="30" fill="#233042"/><rect x="18" y="298" width="98" height="6" fill="#3a4a60"/>'
             '<ellipse cx="44" cy="164" rx="22" ry="8" fill="#9fb0c4" opacity=".6"/><rect x="26" y="206" width="84" height="80" fill="#000" opacity=".3"/></g>')
    # window 340..660 x60..240
    b.append('<g><rect x="332" y="52" width="336" height="196" fill="#07101a" stroke="#3c4c63" stroke-width="6"/><rect x="338" y="58" width="324" height="184" fill="#0b1626"/>'
             '<circle cx="590" cy="102" r="22" fill="#dbe9ff" opacity=".7" filter="url(#blur2)"/><circle cx="590" cy="102" r="50" fill="#9fc4ff" opacity=".14" filter="url(#blur6)"/>'
             '<path d="M338 200 L380 160 L420 190 L470 140 L520 190 L560 170 L662 210 V242 H338Z" fill="#050a11"/><g fill="#ffc46b"><rect x="392" y="196" width="7" height="6" opacity=".7"/><rect x="440" y="190" width="7" height="6" opacity=".5"/><rect x="600" y="204" width="7" height="6" opacity=".6"/></g>'
             f'<svg x="338" y="58" width="324" height="184" viewBox="338 58 324 184" overflow="hidden">{rain(338,58,324,184,44,31,"#a7cdef",.5)}{droplets(338,58,324,184,34,6)}</svg>'
             '<line x1="500" y1="52" x2="500" y2="248" stroke="#3c4c63" stroke-width="5"/><line x1="332" y1="150" x2="668" y2="150" stroke="#3c4c63" stroke-width="3"/>'
             '<path d="M332 52 L366 52 L350 248 L332 248Z M668 52 L634 52 L650 248 L668 248Z" fill="#1e2a3c" opacity=".9"/>'
             '<polygon points="340,248 660,248 790,410 210,410" fill="url(#coneM)" opacity=".22"/></g>')
    # desk 460..680 x 275..400 with printout
    b.append('<g>' + person_shadow(570, 408, 130, 10, .55) +
             '<rect x="470" y="290" width="212" height="110" fill="#271c15"/><rect x="460" y="274" width="224" height="16" fill="url(#wood)" stroke="#6c5649" stroke-width="2.5"/><rect x="460" y="274" width="224" height="2" fill="#fff" opacity=".12"/>'
             '<rect x="476" y="290" width="10" height="116" fill="#1b140f"/><rect x="660" y="290" width="10" height="116" fill="#1b140f"/><rect x="500" y="292" width="140" height="44" fill="#1c140e" stroke="#40302a"/><rect x="560" y="310" width="20" height="4" fill="#8f7040"/>'
             '<rect x="505" y="254" width="130" height="76" fill="#e8eef5" stroke="#d4a353" stroke-width="2" transform="rotate(-2 570 292)"/>'
             '<g transform="rotate(-2 570 292)" stroke="#9ba7b6" stroke-width="2"><line x1="518" y1="270" x2="618" y2="270"/><line x1="518" y1="282" x2="604" y2="282"/><line x1="518" y1="294" x2="612" y2="294"/><line x1="518" y1="306" x2="590" y2="306"/></g>'
             '<g transform="rotate(-2 570 292)"><rect x="560" y="288" width="48" height="10" fill="#d4a353" opacity=".25"/><line x1="518" y1="318" x2="548" y2="318" stroke="#a33a3a" stroke-width="2.4"/></g>'
             '<ellipse cx="500" cy="280" rx="14" ry="3" fill="#1b140f"/><rect x="490" y="262" width="20" height="18" rx="3" fill="#aab7c8"/><ellipse cx="500" cy="262" rx="10" ry="3" fill="#3b2a20"/>'
             '<rect x="650" y="252" width="22" height="22" fill="#6b2a2a"/><rect x="652" y="248" width="20" height="6" fill="#2f4a3a"/>'
             '<g transform="translate(0 36)"><rect x="468" y="206" width="4" height="30" fill="#24303f" transform="rotate(8 468 236)"/><path d="M452 206 l30 -4 l-2 18 h-26z" fill="#1c2a1e" stroke="#d4a353" stroke-width="1.4" transform="rotate(8 468 236)"/></g>'
             '<ellipse cx="480" cy="268" rx="80" ry="44" fill="url(#lampG)" filter="url(#blur6)">' + flicker("1;.9;1;.8;1", "7s") + '</ellipse>'
             '<polygon points="470,274 500,274 640,404 420,404" fill="url(#coneL)" opacity=".28"/></g>')
    # chair
    b.append('<g><rect x="570" y="340" width="70" height="12" rx="4" fill="#1a232f"/><rect x="574" y="352" width="6" height="56" fill="#111820"/><rect x="630" y="352" width="6" height="56" fill="#111820"/><rect x="632" y="290" width="8" height="54" fill="#1a232f"/></g>')
    # duffel (140..340 x 325..459) - hallway nylon bag on floor
    b.append('<g>' + person_shadow(240, 462, 118, 12, .6) +
             '<rect x="140" y="332" width="200" height="126" rx="22" fill="#1c2531" stroke="#5ec2b7" stroke-width="2.5"/><rect x="140" y="332" width="200" height="40" rx="20" fill="#2a3646"/>'
             '<path d="M170 332 C180 300 300 300 310 332" fill="none" stroke="#0f151d" stroke-width="9"/><path d="M170 332 C180 304 300 304 310 332" fill="none" stroke="#3a4a5e" stroke-width="3"/>'
             '<path d="M150 400 H330 M240 332 V458" stroke="#0a0f15" stroke-width="2" opacity=".6"/><rect x="200" y="356" width="80" height="46" rx="3" fill="#10161f" stroke="#d4a353" stroke-width="1.5"/><rect x="208" y="364" width="64" height="4" fill="#5ec2b7" opacity=".5"/><rect x="208" y="374" width="40" height="4" fill="#5ec2b7" opacity=".3"/>'
             '<path d="M150 360 Q160 400 150 440" stroke="#fff" stroke-width="2" fill="none" opacity=".12"/><path d="M296 388 q10 14 4 32" stroke="#d4a353" stroke-width="2" fill="none" opacity=".7"/><rect x="292" y="416" width="10" height="14" rx="2" fill="#d4a353"/>'
             '<path d="M268 440 l40 6 l-6 10 l-40 -6z" fill="#cfd8e3" opacity=".7"/></g>')
    # kettle shelf 740..900 x302..426
    b.append('<g>' + person_shadow(820, 432, 90, 8, .5) +
             '<rect x="730" y="360" width="180" height="12" fill="url(#wood)" stroke="#6c5649"/><rect x="740" y="372" width="10" height="38" fill="#1b140f"/><rect x="890" y="372" width="10" height="38" fill="#1b140f"/><rect x="740" y="300" width="160" height="60" fill="#0f151d" opacity=".0"/>'
             '<rect x="740" y="302" width="160" height="124" fill="none"/>'
             '<ellipse cx="805" cy="338" rx="28" ry="26" fill="#334155" stroke="#d4a353" stroke-width="2"/><rect x="782" y="322" width="46" height="14" fill="#45566c" opacity=".7"/><path d="M830 328 q22 -4 26 14" stroke="#d4a353" stroke-width="3" fill="none"/><path d="M778 336 q-14 -8 -22 -22" stroke="#6b7f98" stroke-width="3" fill="none"/>'
             '<path d="M796 304 q-6 -14 4 -22 M810 304 q6 -14 -4 -24" stroke="#cfe3f5" stroke-width="2" fill="none" opacity=".25"><animate attributeName="opacity" values=".35;.05;.35" dur="4s" repeatCount="indefinite"/></path>'
             '<rect x="858" y="326" width="36" height="34" rx="3" fill="#8f1f1f" stroke="#d4a353" stroke-width="1.5"/><rect x="862" y="330" width="28" height="8" fill="#d4a353" opacity=".5"/><circle cx="876" cy="346" r="6" fill="none" stroke="#d4a353"/>'
             '<rect x="746" y="344" width="26" height="16" fill="#d8dee9" stroke="#8fa0b8"/><rect x="750" y="348" width="18" height="3" fill="#2a3b50"/><rect x="750" y="354" width="12" height="3" fill="#a33a3a"/>'
             '<rect x="742" y="396" width="156" height="30" fill="#161d27" stroke="#2a3a4c"/><path d="M750 404 h60 M750 414 h40" stroke="#33465c" stroke-width="2"/></g>')
    # door right + hall light under it, cork board, posters
    b.append('<g><rect x="926" y="110" width="74" height="300" fill="#0e131b" stroke="#2c3a4c" stroke-width="3"/><rect x="940" y="140" width="46" height="110" fill="#0a0f15" stroke="#33465c"/><rect x="926" y="402" width="74" height="8" fill="#ffc46b" opacity=".5" filter="url(#blur2)"/><circle cx="936" cy="270" r="5" fill="#8f7040"/></g>')
    b.append('<g><rect x="150" y="60" width="130" height="90" fill="#4a3a2c" stroke="#2a1f17" stroke-width="4"/><rect x="156" y="66" width="118" height="78" fill="#7a5a3a"/><g><rect x="164" y="74" width="34" height="26" fill="#e8eef5" transform="rotate(-4 180 86)"/><rect x="206" y="72" width="28" height="34" fill="#f3c84c" transform="rotate(3 220 90)"/><rect x="190" y="108" width="40" height="28" fill="#cfe3f5" transform="rotate(-2 210 120)"/><rect x="240" y="100" width="26" height="30" fill="#d9a0a0" transform="rotate(5 252 114)"/></g><g fill="#d9534f"><circle cx="180" cy="76" r="2.4"/><circle cx="220" cy="74" r="2.4"/><circle cx="210" cy="110" r="2.4"/><circle cx="252" cy="102" r="2.4"/></g><path d="M180 76 L220 74 L210 110 L252 102" stroke="#b33a3a" stroke-width="1" fill="none" opacity=".7"/></g>')
    b.append('<g><rect x="700" y="76" width="70" height="96" fill="#1a2a3a" stroke="#0a0f15" stroke-width="3"/><circle cx="735" cy="112" r="20" fill="none" stroke="#5ec2b7" stroke-width="2" opacity=".6"/><path d="M715 112 h40 M735 92 v40" stroke="#5ec2b7" stroke-width="1" opacity=".5"/><rect x="712" y="150" width="46" height="4" fill="#d4a353" opacity=".5"/></g>')
    b.append(dust(300, 60, 400, 340, 22, 23, "#d8ebff", .4))
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

if __name__ == "__main__":
    print("library", write("rooms/library.svg", library()))
    print("hostel", write("rooms/hostel.svg", hostel()))
