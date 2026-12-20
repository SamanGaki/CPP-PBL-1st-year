from artlib import *

def lab():
    d = COMMON_DEFS + lin("wallG", [(0, "#0e151c"), (1, "#1a2733")]) + lin("floorG", [(0, "#16202a"), (1, "#070a0e")]) + \
        glow("amb", "#e8a94a", .55) + glow("teal", "#5ec2b7", .35) + cone("coneA", "#f2b45a", .55) + cone("coneT", "#9fd8ff", .35) + \
        lin("metal", [(0, "#3b4a5c"), (.5, "#27313e"), (1, "#1a222c")], 1, 0) + lin("wood", [(0, "#4a3a2e"), (1, "#2a2019")]) + \
        lin("glass", [(0, "#8fe0d6"), (1, "#1b4a4c")]) + \
        '''<pattern id="tile" width="40" height="40" patternUnits="userSpaceOnUse"><rect width="40" height="40" fill="#1b2631"/><rect x=".5" y=".5" width="39" height="39" fill="none" stroke="#0b1016" stroke-width="1.2"/><rect width="40" height="3" fill="#fff" opacity=".04"/></pattern>
<pattern id="panel" width="62" height="400" patternUnits="userSpaceOnUse"><rect width="62" height="400" fill="none"/><line x1="0" y1="0" x2="0" y2="400" stroke="#000" stroke-width="2" opacity=".35"/><line x1="2" y1="0" x2="2" y2="400" stroke="#fff" stroke-width="1" opacity=".04"/></pattern>
<pattern id="grate" width="8" height="8" patternUnits="userSpaceOnUse"><path d="M0 8L8 0" stroke="#000" stroke-width="1.6" opacity=".5"/></pattern>'''
    b = []
    b.append('<rect width="1000" height="410" fill="url(#wallG)"/><rect width="1000" height="410" fill="url(#panel)"/>')
    # wainscot tile band
    b.append('<rect y="318" width="1000" height="92" fill="url(#tile)"/><rect y="314" width="1000" height="6" fill="#2d3c4d"/><rect y="314" width="1000" height="2" fill="#fff" opacity=".1"/>')
    b.append(floor_persp(410, line="#8fb4d6", lop=.06))
    b.append('<rect y="404" width="1000" height="9" fill="#0a0f14"/><rect y="404" width="1000" height="2" fill="#5a6e86" opacity=".4"/>')
    # ceiling ducts & pipes
    b.append('<rect width="1000" height="44" fill="#0a0f15"/><rect y="38" width="1000" height="6" fill="#1d2833"/>')
    b.append('<rect x="0" y="12" width="1000" height="16" fill="url(#metal)" opacity=".9" transform="rotate(0)"/><rect y="12" width="1000" height="3" fill="#fff" opacity=".06"/>')
    for x in range(40, 1000, 120):
        b.append(f'<rect x="{x}" y="9" width="8" height="22" fill="#222d3a"/><rect x="{x}" y="9" width="2" height="22" fill="#fff" opacity=".08"/>')
    b.append('<path d="M0 34 H300 Q316 34 316 50 V70" stroke="#2a3a4c" stroke-width="7" fill="none"/><path d="M700 34 H1000" stroke="#3b2f22" stroke-width="5" fill="none"/>')
    # emergency strips (flicker) + glows
    for x0, bg in ((180, "0s"), (610, "-1.3s")):
        b.append(f'<g><ellipse cx="{x0+110}" cy="40" rx="190" ry="50" fill="url(#amb)" filter="url(#blur14)"/>'
                 f'<polygon points="{x0+10},28 {x0+210},28 {x0+330},410 {x0-110},410" fill="url(#coneA)" opacity=".55"/>'
                 f'<rect x="{x0}" y="18" width="220" height="9" rx="4" fill="#ffd28a"/><rect x="{x0}" y="18" width="220" height="3" rx="2" fill="#fff6dc"/>'
                 f'{flicker("1;.4;1;.9;.2;1;.7;1","4.2s",bg)}</g>')
    # window with rain (moon)
    b.append('<g><rect x="655" y="78" width="160" height="172" fill="#06101a" stroke="#344559" stroke-width="6"/><rect x="660" y="83" width="150" height="162" fill="#0a1a2a"/>'
             '<circle cx="770" cy="118" r="20" fill="#cfe3f5" opacity=".75" filter="url(#blur2)"/><circle cx="770" cy="118" r="38" fill="#9fc4e8" opacity=".14" filter="url(#blur6)"/>'
             '<path d="M660 190 L700 160 L730 180 L760 150 L810 188 V245 H660Z" fill="#050b12"/><rect x="684" y="196" width="10" height="8" fill="#e8a94a" opacity=".7"/><rect x="738" y="188" width="10" height="8" fill="#e8a94a" opacity=".5"/>'
             f'<svg x="660" y="83" width="150" height="162" viewBox="660 83 150 162" overflow="hidden">{rain(660,83,150,162,22,4,"#a7cdef",.5)}{droplets(660,83,150,162,16,8)}</svg>'
             '<line x1="735" y1="78" x2="735" y2="250" stroke="#344559" stroke-width="5"/><line x1="655" y1="164" x2="815" y2="164" stroke="#344559" stroke-width="5"/>'
             '<polygon points="660,245 810,245 880,410 590,410" fill="url(#coneT)" opacity=".22"/><rect x="650" y="248" width="170" height="8" fill="#2a3a4c"/></g>')
    # whiteboard (120..370 x 84..224)
    b.append('<g><rect x="116" y="80" width="258" height="148" rx="4" fill="url(#metal)" stroke="#6a7d95" stroke-width="3"/><rect x="128" y="92" width="234" height="124" fill="#dfe7ee"/>'
             '<rect x="128" y="92" width="234" height="124" fill="url(#shadeDown)" opacity=".4"/>'
             '<path d="M145 125 Q180 98 215 125 T285 125" fill="none" stroke="#284b7a" stroke-width="2.4"/><path d="M145 132 Q180 108 215 132 T285 132" fill="none" stroke="#a33a3a" stroke-width="1.4" opacity=".6"/>'
             '<text x="142" y="154" font-family="monospace" font-size="13" fill="#223042">F(w) = ∫ x(t)e^-iwt dt</text>'
             '<text x="270" y="108" font-family="monospace" font-size="10" fill="#2b4a6a">δ=0.04</text>'
             '<path d="M300 160 h40 m-40 8 h30" stroke="#223042" stroke-width="1.6"/><rect x="142" y="172" width="165" height="28" rx="12" fill="none" stroke="#b93838" stroke-width="2.2"/>'
             '<text x="150" y="190" font-family="monospace" font-size="11.5" fill="#9c2222" font-weight="bold">Subject 07 Drift!</text>'
             '<rect x="140" y="218" width="60" height="8" fill="#2a3340"/><rect x="146" y="214" width="22" height="5" rx="2" fill="#b93838"/><rect x="172" y="214" width="22" height="5" rx="2" fill="#284b7a"/>'
             '<path d="M232 190 l12 -8 l12 8" stroke="#5a7090" stroke-width="1.3" fill="none"/></g>')
    # fume hood (435..625 x160..410)
    b.append('<g><rect x="430" y="150" width="200" height="262" fill="#0a0f15"/><rect x="435" y="160" width="190" height="250" fill="url(#metal)" stroke="#53657c" stroke-width="3"/>'
             '<rect x="450" y="190" width="160" height="125" fill="#0b1219" stroke="#5ec2b7" stroke-width="2"/><rect x="450" y="190" width="160" height="125" fill="url(#glass)" opacity=".18"/>'
             '<polygon points="452,192 520,192 452,262" fill="#fff" opacity=".07"/><line x1="450" y1="252" x2="610" y2="252" stroke="#5ec2b7" stroke-width="1" opacity=".3"/>'
             '<rect x="448" y="186" width="164" height="8" fill="#26313f"/><rect x="448" y="313" width="164" height="8" fill="#26313f"/><circle cx="530" cy="190" r="3" fill="#5ec2b7"/>'
             '<path d="M485 310 L495 265 L515 265 L525 310 Z" fill="#5ec2b7" opacity=".4" stroke="#8ad9cf" stroke-width="1.5"/><rect x="496" y="258" width="18" height="8" fill="#8ad9cf" opacity=".6"/>'
             '<path d="M489 296 L521 296 L525 310 L485 310Z" fill="#5ec2b7" opacity=".5"/>'
             '<circle cx="470" cy="292" r="12" fill="#5ec2b7" opacity=".2"/><path d="M462 280 L478 280 L482 300 L458 300Z" fill="#8ad9cf" opacity=".4"/>'
             '<rect x="550" y="250" width="28" height="60" rx="4" fill="#3a4a5e" stroke="#8da0b8"/><rect x="556" y="262" width="16" height="20" fill="#d4a353" opacity=".6"/>'
             '<rect x="572" y="210" width="32" height="42" rx="2" fill="#f3c84c" stroke="#9f7a18" stroke-width="1.5" transform="rotate(4 588 230)"/>'
             '<line x1="578" y1="224" x2="598" y2="224" stroke="#5a450b" stroke-width="2"/><line x1="578" y1="234" x2="596" y2="234" stroke="#5a450b" stroke-width="2"/>'
             '<rect x="450" y="332" width="160" height="70" fill="#141c26" stroke="#3a4a5e"/><line x1="530" y1="332" x2="530" y2="402" stroke="#0a0f15" stroke-width="2"/><rect x="520" y="360" width="4" height="14" rx="1" fill="#8da0b8"/><rect x="536" y="360" width="4" height="14" rx="1" fill="#8da0b8"/>'
             '<circle cx="456" cy="176" r="7" fill="#d9534f"><animate attributeName="opacity" values="1;.25;1" dur="1.4s" repeatCount="indefinite"/></circle><circle cx="456" cy="176" r="14" fill="#d9534f" opacity=".25" filter="url(#blur6)"><animate attributeName="opacity" values=".4;0;.4" dur="1.4s" repeatCount="indefinite"/></circle>'
             '<text x="470" y="180" font-family="monospace" font-size="11" fill="#e2a856">EXHAUST: OFF</text>'
             '<rect x="580" y="168" width="40" height="12" fill="#0a0f15"/><path d="M584 174 h32" stroke="#5ec2b7" stroke-width="2" stroke-dasharray="3 2"/></g>')
    # exhaust duct up to ceiling
    b.append('<rect x="505" y="44" width="50" height="108" fill="url(#metal)" stroke="#4a5b70" stroke-width="2"/><rect x="505" y="44" width="50" height="108" fill="url(#grate)" opacity=".5"/><rect x="498" y="140" width="64" height="14" fill="#2a3644"/>')
    # door (860..975 x110..410) + reader
    b.append('<g><rect x="858" y="104" width="124" height="308" fill="#0a0f15"/><rect x="864" y="110" width="112" height="300" fill="#18222e" stroke="#3b4a5e" stroke-width="3"/>'
             '<rect x="884" y="136" width="70" height="122" fill="#071018" stroke="#42566f" stroke-width="2"/><polygon points="886,138 934,138 886,200" fill="#fff" opacity=".06"/>'
             '<path d="M890 160 v90 M905 160 v90 M920 160 v90 M935 160 v90" stroke="#1d2d3c" stroke-width="1.5"/><rect x="866" y="290" width="108" height="6" fill="#0a0f15" opacity=".5"/>'
             '<rect x="872" y="300" width="96" height="104" fill="#121b25" stroke="#2b3a4d"/><rect x="940" y="340" width="6" height="26" rx="2" fill="#a4b3c6"/>'
             '<rect x="822" y="206" width="36" height="66" rx="5" fill="#1a2430" stroke="#5ec2b7" stroke-width="2"/><rect x="828" y="214" width="24" height="18" fill="#0b2a2a"/><rect x="830" y="217" width="20" height="3" fill="#5ec2b7" opacity=".7"/><rect x="830" y="223" width="12" height="3" fill="#5ec2b7" opacity=".5"/>'
             '<rect x="830" y="240" width="20" height="12" rx="1" fill="#0e1822" stroke="#2f4258"/><circle cx="840" cy="262" r="4.5" fill="#d9534f"><animate attributeName="fill" values="#d9534f;#d9534f;#5ec2b7;#d9534f" dur="5s" repeatCount="indefinite"/></circle>'
             '<circle cx="840" cy="262" r="12" fill="#d9534f" opacity=".25" filter="url(#blur2)"><animate attributeName="opacity" values=".4;.05;.4" dur="1.6s" repeatCount="indefinite"/></circle></g>')
    # workbench (130..370 x 295..436) with props
    b.append('<g>' + person_shadow(250, 440, 140, 12, .5) +
             '<rect x="146" y="352" width="12" height="86" fill="#1b140f"/><rect x="340" y="352" width="12" height="86" fill="#1b140f"/><rect x="160" y="372" width="180" height="60" fill="#18120e" stroke="#2c211a"/>'
             '<line x1="250" y1="372" x2="250" y2="432" stroke="#0a0705"/><rect x="244" y="394" width="12" height="3" fill="#8f7040"/>'
             '<rect x="126" y="336" width="248" height="18" fill="url(#wood)" stroke="#6c5649" stroke-width="2"/><rect x="126" y="336" width="248" height="3" fill="#fff" opacity=".1"/>'
             '<rect x="155" y="292" width="78" height="46" rx="3" fill="#232c39" stroke="#53637a" stroke-width="2"/><rect x="163" y="300" width="46" height="30" fill="#0a2224"/><polyline points="166,316 175,306 184,324 193,310 203,318" fill="none" stroke="#5ec2b7" stroke-width="2"><animate attributeName="points" values="166,316 175,306 184,324 193,310 203,318;166,318 175,312 184,318 193,306 203,320;166,316 175,306 184,324 193,310 203,318" dur="2.4s" repeatCount="indefinite"/></polyline>'
             '<circle cx="219" cy="308" r="4" fill="#d4a353"/><circle cx="219" cy="322" r="4" fill="#3a4a5e"/><rect x="163" y="300" width="46" height="30" fill="#5ec2b7" opacity=".12" filter="url(#blur2)"/>'
             '<ellipse cx="285" cy="338" rx="22" ry="5" fill="#2a1d14"/><ellipse cx="285" cy="337" rx="18" ry="4" fill="#8f6743"/><ellipse cx="290" cy="341" rx="10" ry="2.4" fill="#2a1408" opacity=".8"/>'
             '<polygon points="274,334 282,318 294,330 288,337" fill="#d8dee9"/><polygon points="300,336 310,326 316,338" fill="#cbd5e1"/><polygon points="262,337 270,330 274,338" fill="#e5eaf2" opacity=".8"/>'
             '<path d="M236 333 q10 -9 20 0" stroke="#5ec2b7" stroke-width="1.4" fill="none" opacity=".5"/><rect x="320" y="318" width="22" height="18" fill="#c9b27e" stroke="#7a6a44"/><rect x="334" y="300" width="3" height="18" fill="#d9534f"/>'
             '<path d="M240 322 C250 312 260 330 270 322" stroke="#2b3a4c" stroke-width="2" fill="none"/></g>')
    # wastebasket (310..420 x408..504)
    b.append('<g>' + person_shadow(360, 500, 52, 8, .55) +
             '<polygon points="322,416 388,416 378,494 334,494" fill="#1e2733" stroke="#4f5f75" stroke-width="2"/><polygon points="322,416 388,416 386,426 324,426" fill="#303e50"/>'
             '<path d="M336 436 L376 436 M338 456 L374 456 M340 476 L372 476" stroke="#000" stroke-width="2" opacity=".35"/>'
             '<polygon points="342,422 356,408 370,420 353,432" fill="#e2e8f0" opacity=".92"/><polygon points="334,424 346,414 352,426" fill="#cfd8e3"/><polygon points="360,420 372,412 378,424" fill="#f0f3f7" opacity=".8"/>'
             '<polygon points="326,502 338,496 346,504" fill="#cbd5e1" opacity=".6"/></g>')
    # specimen cabinet (665..815 x315..440)  locked
    b.append('<g>' + person_shadow(740, 446, 90, 8, .5) +
             '<rect x="662" y="310" width="156" height="134" rx="3" fill="#0a0f15"/><rect x="666" y="314" width="148" height="126" rx="3" fill="url(#metal)" stroke="#56667d" stroke-width="2.5"/>'
             '<line x1="740" y1="314" x2="740" y2="440" stroke="#0e141b" stroke-width="4"/><line x1="740" y1="314" x2="741" y2="440" stroke="#fff" stroke-width="1" opacity=".1"/>'
             '<path d="M674 330 h58 M674 340 h58 M748 330 h58 M748 340 h58" stroke="#0a0f15" stroke-width="2" opacity=".7"/>'
             '<rect x="672" y="352" width="60" height="62" fill="#9fb6cc" opacity=".08" stroke="#3b4a5e"/><rect x="748" y="352" width="60" height="62" fill="#9fb6cc" opacity=".08" stroke="#3b4a5e"/>'
             '<rect x="722" y="372" width="14" height="22" rx="3" fill="#222d3b" stroke="#d4a353" stroke-width="2"/><circle cx="729" cy="382" r="3" fill="#d4a353"/><rect x="744" y="372" width="14" height="22" rx="3" fill="#222d3b" stroke="#d4a353" stroke-width="2"/><circle cx="751" cy="382" r="3" fill="#d4a353"/>'
             '<path d="M736 392 q-4 14 4 14 q8 0 4 -14" stroke="#d4a353" stroke-width="2.5" fill="none"/>'
             '<rect x="690" y="318" width="26" height="9" fill="#d9534f" opacity=".8"/><rect x="772" y="318" width="26" height="9" fill="#0a0f15" stroke="#d4a353" stroke-width=".8"/></g>')
    # stool near workbench, wall shelf w/ jars left of window
    b.append('<g><rect x="396" y="300" width="1" height="0"/><rect x="640" y="250" width="0" height="0"/></g>')
    b.append('<g><rect x="30" y="140" width="84" height="6" fill="#2a2018"/><rect x="38" y="112" width="16" height="28" rx="3" fill="#5ec2b7" opacity=".35" stroke="#8ad9cf"/><rect x="60" y="104" width="18" height="36" rx="3" fill="#d4a353" opacity=".3" stroke="#d4a353"/><rect x="84" y="118" width="20" height="22" rx="3" fill="#9fb6cc" opacity=".3" stroke="#9fb6cc"/><rect x="30" y="200" width="84" height="6" fill="#2a2018"/><rect x="38" y="170" width="24" height="30" fill="#273445" stroke="#4a5b70"/><rect x="68" y="176" width="34" height="24" fill="#1b2430" stroke="#4a5b70"/></g>')
    # wall poster / hazard sign
    b.append('<g><rect x="396" y="100" width="28" height="36" fill="#f3c84c"/><path d="M410 108 l10 18 h-20z" fill="none" stroke="#111" stroke-width="2.4"/><rect x="396" y="100" width="28" height="36" fill="none" stroke="#111" stroke-width="1.5"/></g>')
    # floor: chalk outline, evidence tents, tape, reflection under fume hood
    b.append('<g opacity=".8"><path d="M470 448 C464 438 480 430 492 436 C500 428 516 430 518 440 L560 452 L592 438 L600 448 L566 470 L586 508 L572 514 L548 478 L520 480 L500 520 L484 514 L498 470 Z" fill="none" stroke="#e8edf3" stroke-width="2.2" stroke-dasharray="1 0" opacity=".45"/></g>')
    b.append('<g><polygon points="450,498 466,498 462,478 454,478" fill="#f3c84c" stroke="#7a5a10"/><text x="455" y="494" font-family="monospace" font-size="9" fill="#222" font-weight="bold">1</text>'
             '<polygon points="610,486 626,486 622,466 614,466" fill="#f3c84c" stroke="#7a5a10"/><text x="615" y="482" font-family="monospace" font-size="9" fill="#222" font-weight="bold">2</text></g>')
    b.append('<line x1="415" y1="458" x2="625" y2="478" stroke="#d4a353" stroke-width="3" stroke-dasharray="14 8" opacity=".55"/>')
    b.append('<ellipse cx="530" cy="470" rx="170" ry="26" fill="#e8a94a" opacity=".1" filter="url(#blur14)"/>')
    b.append('<ellipse cx="500" cy="480" rx="90" ry="14" fill="#5ec2b7" opacity=".12" filter="url(#blur6)"><animate attributeName="opacity" values=".16;.06;.16" dur="3s" repeatCount="indefinite"/></ellipse>')
    # dust in the cone
    b.append(dust(150, 40, 740, 360, 26, 9))
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

if __name__ == "__main__":
    print("lab", write("rooms/lab_302.svg", lab()))
