from artlib import *
from gen_rooms_b import floor_planks

# ============================================================ PROF OFFICE
def prof_office():
    d = COMMON_DEFS + lin("wallG", [(0, "#1c1418"), (1, "#2c1d1d")]) + lin("floorG", [(0, "#2a1a15"), (1, "#0b0607")]) + \
        glow("lampG", "#6df0a0", .5) + glow("warm", "#ffb64d", .4) + cone("coneG", "#7dffb0", .35) + cone("coneM", "#a8c8ff", .3) + \
        lin("mahog", [(0, "#5a3326"), (1, "#2a140e")]) + lin("leather", [(0, "#3a1f1c"), (1, "#170a0a")], 1, 1) + \
        '<pattern id="wains" width="70" height="120" patternUnits="userSpaceOnUse"><rect x="6" y="8" width="58" height="104" fill="none" stroke="#000" stroke-opacity=".4" stroke-width="2"/><rect x="8" y="10" width="54" height="100" fill="none" stroke="#fff" stroke-opacity=".05"/></pattern>' \
        '<pattern id="damask" width="40" height="44" patternUnits="userSpaceOnUse"><path d="M20 4 q10 12 0 24 q-10 -12 0 -24z M20 28 q8 6 0 14 q-8 -8 0 -14z" fill="#d4a353" opacity=".05"/></pattern>'
    b = ['<rect width="1000" height="410" fill="url(#wallG)"/><rect width="1000" height="410" fill="url(#damask)"/>']
    b.append('<rect y="290" width="1000" height="120" fill="#1e1210"/><rect y="290" width="1000" height="120" fill="url(#wains)"/><rect y="286" width="1000" height="8" fill="#3a2217"/><rect y="286" width="1000" height="2" fill="#d4a353" opacity=".25"/>')
    b.append(floor_planks(base="#2a1a15"))
    # persian rug
    b.append('<polygon points="160,470 760,470 860,556 60,556" fill="#4a1a1c"/><polygon points="190,478 730,478 810,550 112,550" fill="none" stroke="#d4a353" stroke-width="2.4" opacity=".4"/><polygon points="230,488 690,488 750,544 168,544" fill="#3a1416" stroke="#d4a353" stroke-width="1" opacity=".5"/><ellipse cx="460" cy="514" rx="120" ry="14" fill="none" stroke="#d4a353" opacity=".25"/>')
    b.append('<rect y="404" width="1000" height="10" fill="#140a08"/><rect y="404" width="1000" height="2" fill="#d4a353" opacity=".2"/>')
    # crown molding
    b.append('<rect width="1000" height="26" fill="#120a09"/><rect y="22" width="1000" height="6" fill="#3a2217"/><rect y="22" width="1000" height="1.5" fill="#d4a353" opacity=".3"/>')
    # bookshelf far left
    b.append('<g><rect x="20" y="60" width="104" height="350" fill="#1b100c" stroke="#47382e" stroke-width="3"/>' + "".join(books(26, 66 + k * 86, 92, 76, 40 + k, ["#3a2a2a", "#2a3a2f", "#5a4630", "#2b2b45"]) + f'<rect x="20" y="{142+k*86}" width="104" height="7" fill="#3d2d20"/>' for k in range(4)) + '</g>')
    # plaques / diplomas (160..460 x 90..180)
    for x, w in ((160, 130), (330, 130)):
        b.append(f'<g><rect x="{x}" y="90" width="{w}" height="90" fill="#2a1f1b" stroke="#d4a353" stroke-width="2.2"/><rect x="{x+8}" y="98" width="{w-16}" height="74" fill="#d9d0b8" opacity=".85"/>'
                 f'<g stroke="#6b5a3a" stroke-width="1.6"><line x1="{x+22}" y1="116" x2="{x+w-22}" y2="116"/><line x1="{x+30}" y1="128" x2="{x+w-30}" y2="128"/><line x1="{x+26}" y1="140" x2="{x+w-26}" y2="140"/></g><circle cx="{x+w/2}" cy="156" r="8" fill="#a33a3a"/><circle cx="{x+w/2}" cy="156" r="4" fill="#7a2020"/></g>')
    b.append('<g><rect x="490" y="106" width="30" height="50" fill="#1a1a22" stroke="#d4a353"/><circle cx="505" cy="124" r="10" fill="#cdb98a" opacity=".6"/><rect x="496" y="140" width="18" height="6" fill="#8a7a58"/></g>')
    # window with blinds 540..720 x70..250
    b.append('<g><rect x="548" y="62" width="176" height="192" fill="#06101a" stroke="#4a3426" stroke-width="7"/><circle cx="660" cy="108" r="16" fill="#cfe3f5" opacity=".7" filter="url(#blur2)"/>'
             f'<svg x="554" y="68" width="164" height="180" viewBox="554 68 164 180" overflow="hidden">{rain(554,68,164,180,22,51,"#a7cdef",.45)}{droplets(554,68,164,180,12,9)}</svg>'
             + "".join(f'<rect x="554" y="{68+i*14}" width="164" height="8" fill="#2a1d16" opacity="{.9 if i<5 else .5}"/><rect x="554" y="{68+i*14}" width="164" height="1.5" fill="#fff" opacity=".1"/>' for i in range(13)) +
             '<line x1="720" y1="68" x2="720" y2="190" stroke="#d4a353" stroke-width="1.2" opacity=".5"/><rect x="716" y="190" width="8" height="12" fill="#d4a353" opacity=".7"/>'
             '<polygon points="560,250 722,250 860,410 440,410" fill="url(#coneM)" opacity=".16"/></g>')
    # desk + binder (220..460 x295..420)
    b.append('<g>' + person_shadow(340, 424, 160, 12, .6) +
             '<rect x="212" y="316" width="256" height="100" fill="url(#mahog)" stroke="#754c3b" stroke-width="2.5"/><rect x="206" y="298" width="268" height="20" fill="#4a2a1f" stroke="#8a5a45" stroke-width="2"/><rect x="206" y="298" width="268" height="3" fill="#fff" opacity=".14"/>'
             '<rect x="224" y="326" width="104" height="82" fill="none" stroke="#1b0d09" stroke-width="3"/><rect x="340" y="326" width="116" height="82" fill="none" stroke="#1b0d09" stroke-width="3"/><circle cx="276" cy="346" r="4" fill="#d4a353"/><circle cx="398" cy="346" r="4" fill="#d4a353"/><path d="M236 366 h80 M352 366 h96" stroke="#1b0d09" stroke-width="2" opacity=".5"/>'
             '<rect x="274" y="278" width="124" height="22" fill="#d4a353" stroke="#7c5619" stroke-width="2" opacity=".92"/><rect x="274" y="278" width="124" height="22" fill="url(#shadeDown)" opacity=".4"/><rect x="274" y="266" width="124" height="14" fill="#b88a3c" stroke="#7c5619"/><path d="M286 270 h60" stroke="#fff" opacity=".25" stroke-width="2"/><rect x="320" y="282" width="32" height="12" fill="#1b0d09" opacity=".6"/>'
             '<rect x="230" y="286" width="30" height="14" fill="#e9e0c8" transform="rotate(-4 230 286)"/><rect x="408" y="284" width="40" height="14" fill="#d8cfb4" transform="rotate(3 408 284)"/>'
             '<rect x="224" y="256" width="4" height="40" fill="#1a3a2a"/><path d="M200 262 Q226 232 256 262 L256 270 L200 270Z" fill="#0f5a3a" stroke="#d4a353" stroke-width="1.5"/><rect x="202" y="268" width="52" height="3" fill="#baffd0"/>'
             '<ellipse cx="228" cy="288" rx="100" ry="46" fill="url(#lampG)" filter="url(#blur6)">' + flicker("1;.92;1;.85;1", "6.5s") + '</ellipse><polygon points="204,272 252,272 420,400 130,400" fill="url(#coneG)" opacity=".5"/></g>')
    # leather chair behind desk / globe
    b.append('<g><path d="M300 184 Q340 160 380 184 L388 290 L292 290Z" fill="url(#leather)" stroke="#3a2a22" stroke-width="2"/><rect x="308" y="196" width="64" height="70" rx="8" fill="#241210" opacity=".6"/><g fill="#d4a353" opacity=".5"><circle cx="318" cy="206" r="1.6"/><circle cx="340" cy="204" r="1.6"/><circle cx="362" cy="206" r="1.6"/></g></g>')
    b.append('<g><circle cx="470" cy="276" r="16" fill="#1b3a4a" stroke="#d4a353" stroke-width="2"/><path d="M458 270 q8 -6 14 2 q4 8 -6 10 q-6 -2 -8 -12z" fill="#3a7a5a" opacity=".7"/><rect x="468" y="292" width="4" height="8" fill="#d4a353"/><rect x="460" y="298" width="20" height="4" fill="#d4a353"/></g>')
    # shredder (520..700 x358..482)
    b.append('<g>' + person_shadow(610, 488, 100, 10, .6) +
             '<rect x="526" y="364" width="168" height="40" rx="5" fill="#1b2430" stroke="#d9534f" stroke-width="2.5"/><rect x="540" y="374" width="130" height="8" fill="#050709"/><line x1="545" y1="382" x2="675" y2="382" stroke="#e2e8f0" stroke-width="3" stroke-dasharray="10 6"/>'
             '<circle cx="682" cy="386" r="4" fill="#d9534f"><animate attributeName="opacity" values="1;.2;1" dur="1.2s" repeatCount="indefinite"/></circle>'
             '<path d="M532 404 L688 404 L676 482 L544 482Z" fill="#161d27" stroke="#d9534f" stroke-width="2.5"/><path d="M542 412 L678 412" stroke="#000" opacity=".4" stroke-width="2"/>'
             '<g stroke="#e2e8f0" stroke-width="1.4" opacity=".75"><path d="M550 420 q10 12 24 6 M580 424 q12 10 26 -2 M616 420 q8 14 26 8 M556 440 q12 8 22 -2 M596 444 q12 12 28 0 M640 442 q8 10 22 4 M566 462 q14 6 30 -4 M612 464 q14 8 30 -2"/></g>'
             '<path d="M548 480 l10 -10 l8 12z M630 482 l12 -6 l6 8z" fill="#e2e8f0" opacity=".5"/></g>')
    # coat rack (760..900 x168..382)
    b.append('<g>' + person_shadow(830, 414, 54, 7, .5) + '<line x1="830" y1="150" x2="830" y2="410" stroke="#6c5649" stroke-width="8"/><line x1="830" y1="150" x2="830" y2="410" stroke="#fff" stroke-width="1.5" opacity=".15"/>'
             '<path d="M806 410 L830 396 L854 410" stroke="#4a382c" stroke-width="7" fill="none"/><path d="M820 150 Q800 150 796 170 M840 150 Q860 150 864 170" stroke="#8a6a50" stroke-width="5" fill="none"/>'
             '<path d="M775 215 L885 215 L865 340 L795 340 Z" fill="#1f2937" stroke="#52657d" stroke-width="2"/><path d="M775 215 L885 215 L880 238 L780 238Z" fill="#2c3848"/><path d="M830 215 V340" stroke="#0f151d" stroke-width="2"/><rect x="842" y="262" width="22" height="30" fill="#f3c84c" stroke="#9f7a18" transform="rotate(5 853 277)"/><line x1="846" y1="270" x2="860" y2="270" stroke="#5a450b" stroke-width="1.6" transform="rotate(5 853 277)"/><line x1="846" y1="278" x2="858" y2="278" stroke="#5a450b" stroke-width="1.6" transform="rotate(5 853 277)"/>'
             '<path d="M838 225 l-4 -18 q4 -4 8 0z" fill="#8a97a8"/><path d="M795 340 Q830 352 865 340 L862 372 Q830 382 798 372Z" fill="#161d27" opacity=".0"/></g>')
    b.append('<g><path d="M890 350 Q920 340 930 360 L926 400 L894 404Z" fill="#2a1b17" stroke="#4a382c"/><ellipse cx="910" cy="346" rx="24" ry="6" fill="#2a1d16"/><path d="M900 346 Q906 310 898 296 M912 346 Q918 304 928 300" stroke="#3a6a3a" stroke-width="3" fill="none"/></g>')
    b.append(dust(150, 60, 700, 340, 24, 31, "#baffd0", .35))
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

# ============================================================ SECURITY
def security():
    d = COMMON_DEFS + lin("wallG", [(0, "#0b1118"), (1, "#141d27")]) + lin("floorG", [(0, "#0f161e"), (1, "#05080b")]) + \
        glow("crtG", "#5ec2b7", .45) + glow("redG", "#ff3b3b", .55) + cone("coneC", "#5ec2b7", .28) + cone("coneR", "#ff4a4a", .28) + \
        lin("metal", [(0, "#3b4a5c"), (.5, "#26303d"), (1, "#18202a")], 1, 0) + lin("wood", [(0, "#4a382c"), (1, "#271c15")]) + \
        '<pattern id="scan" width="4" height="4" patternUnits="userSpaceOnUse"><rect width="4" height="1.4" fill="#000" opacity=".28"/></pattern>' \
        '<pattern id="conc" width="80" height="60" patternUnits="userSpaceOnUse"><rect width="80" height="60" fill="none" stroke="#000" stroke-opacity=".25"/></pattern>'
    b = ['<rect width="1000" height="410" fill="url(#wallG)"/><rect width="1000" height="410" fill="url(#conc)"/>']
    b.append('<rect y="352" width="1000" height="58" fill="#0a1016" opacity=".6"/>' + floor_persp(410, line="#5ec2b7", lop=.05, nlines=10, hlines=5))
    b.append('<rect y="404" width="1000" height="9" fill="#06090d"/><rect y="404" width="1000" height="2" fill="#2c3a4c"/>')
    # ceiling & alarm beacon (red rotating)
    b.append('<rect width="1000" height="30" fill="#06090d"/><rect y="26" width="1000" height="5" fill="#1d2833"/><path d="M0 18 H1000" stroke="#1a2430" stroke-width="6"/>')
    b.append('<g><rect x="926" y="30" width="40" height="14" fill="#2a3340"/><path d="M930 44 Q946 24 962 44Z" fill="#6a1010" stroke="#3a0a0a"/><polygon points="946,40 1000,410 760,410" fill="url(#coneR)" opacity="0"><animate attributeName="opacity" values="0;.4;0;0" dur="2s" repeatCount="indefinite"/></polygon><circle cx="946" cy="40" r="46" fill="url(#redG)" filter="url(#blur6)" opacity="0"><animate attributeName="opacity" values="0;.9;0;0" dur="2s" repeatCount="indefinite"/></circle></g>')
    # monitor wall (extra small CCTV tiles) 430..640 x60..250 plus cam grid
    b.append('<g><rect x="430" y="56" width="214" height="176" rx="4" fill="#0c1319" stroke="#2f3d50" stroke-width="3"/>')
    import random
    r = random.Random(8)
    for i in range(2):
        for j in range(3):
            x = 438 + j * 69; y = 64 + i * 82
            live = (i, j) != (1, 1)
            b.append(f'<g><rect x="{x}" y="{y}" width="64" height="76" fill="{"#0a1d20" if live else "#05070a"}" stroke="#1e2d3d"/>')
            if live:
                b.append(f'<rect x="{x}" y="{y}" width="64" height="76" fill="#5ec2b7" opacity=".1"><animate attributeName="opacity" values=".1;.2;.08;.16;.1" dur="{3+r.random()*3:.1f}s" repeatCount="indefinite"/></rect>'
                         f'<path d="M{x+6} {y+60} h52 M{x+14} {y+60} v-24 h14 v24 M{x+38} {y+60} v-34 h14 v34" stroke="#5ec2b7" stroke-width="1" fill="none" opacity=".6"/>')
            else:
                b.append(f'<g><rect x="{x}" y="{y}" width="64" height="76" fill="#1a0a0a"/><path d="M{x+18} {y+26} l28 24 m0 -24 l-28 24" stroke="#d9534f" stroke-width="2" opacity=".8"><animate attributeName="opacity" values=".9;.2;.9" dur="1.5s" repeatCount="indefinite"/></path></g>')
            b.append(f'<rect x="{x}" y="{y}" width="64" height="76" fill="url(#scan)"/><circle cx="{x+6}" cy="{y+7}" r="2" fill="#d9534f"/></g>')
    b.append('<ellipse cx="540" cy="150" rx="150" ry="90" fill="url(#crtG)" filter="url(#blur14)" opacity=".5"/></g>')
    # cctv console 120..400 x134..280
    b.append('<g>' + person_shadow(260, 296, 160, 10, .55) +
             '<rect x="116" y="130" width="288" height="154" rx="6" fill="url(#metal)" stroke="#475970" stroke-width="3"/>'
             '<rect x="136" y="148" width="115" height="72" fill="#0c2023" stroke="#5ec2b7" stroke-width="2"/><rect x="136" y="148" width="115" height="72" fill="#5ec2b7" opacity=".12"><animate attributeName="opacity" values=".1;.2;.12" dur="2.4s" repeatCount="indefinite"/></rect>'
             '<path d="M136 205 h115 M150 205 v-30 h20 v30 M200 205 v-40 h22 v40" stroke="#5ec2b7" stroke-width="1.2" fill="none" opacity=".5"/><circle cx="192" cy="184" r="14" fill="#d4a353" opacity=".5"/><rect x="136" y="148" width="115" height="72" fill="url(#scan)"/>'
             '<text x="145" y="166" font-family="monospace" font-size="11" fill="#5ec2b7">CAM 3B 11:22PM</text><rect x="136" y="148" width="115" height="3" fill="#bff7ef" opacity=".2"><animate attributeName="y" values="148;217;148" dur="5s" repeatCount="indefinite"/></rect>'
             '<rect x="268" y="148" width="115" height="72" fill="#0d1117" stroke="#d9534f" stroke-width="2"/><rect x="268" y="148" width="115" height="72" fill="url(#scan)"/><text x="285" y="188" font-family="monospace" font-size="12" fill="#d9534f"><animate attributeName="opacity" values="1;.3;1;1;.5;1" dur="2.6s" repeatCount="indefinite"/>NO SIGNAL</text>'
             '<rect x="136" y="232" width="248" height="42" rx="3" fill="#0e151d" stroke="#2c3a4c"/><g fill="#26323f"><rect x="144" y="240" width="24" height="10"/><rect x="172" y="240" width="24" height="10"/><rect x="200" y="240" width="24" height="10"/><rect x="144" y="254" width="24" height="10"/><rect x="172" y="254" width="24" height="10"/></g><circle cx="256" cy="246" r="5" fill="#d4a353"/><circle cx="276" cy="246" r="5" fill="#5ec2b7"><animate attributeName="opacity" values="1;.2;1" dur="1.9s" repeatCount="indefinite"/></circle><circle cx="296" cy="246" r="5" fill="#d9534f"/><rect x="316" y="238" width="56" height="28" fill="#17212d" stroke="#2f4258"/><line x1="324" y1="252" x2="364" y2="252" stroke="#5ec2b7" stroke-width="1.6"/>'
             '<polygon points="140,222 250,222 330,400 80,400" fill="url(#coneC)" opacity=".25"/></g>')
    # breaker panel 140..300 x336..470
    b.append('<g>' + person_shadow(220, 474, 86, 8, .5) +
             '<rect x="140" y="336" width="160" height="134" rx="4" fill="url(#metal)" stroke="#64748b" stroke-width="2.5"/><rect x="146" y="342" width="148" height="122" fill="none" stroke="#0a0f15" stroke-width="2"/>'
             '<rect x="165" y="362" width="110" height="82" fill="#0f141a" stroke="#d4a353"/>'
             + "".join(f'<g><rect x="{172+i*17}" y="370" width="12" height="28" fill="#1c2530" stroke="#3a4a5e"/><rect x="{174+i*17}" y="{372 if i!=3 else 386}" width="8" height="12" fill="{"#d9534f" if i==3 else "#8da0b8"}"/></g>' for i in range(6)) +
             '<line x1="185" y1="410" x2="255" y2="410" stroke="#d9534f" stroke-width="4"/><g fill="#d4a353" opacity=".6"><rect x="172" y="420" width="12" height="3"/><rect x="190" y="420" width="12" height="3"/><rect x="208" y="420" width="12" height="3"/></g>'
             '<circle cx="154" cy="350" r="2.4" fill="#8da0b8"/><circle cx="286" cy="350" r="2.4" fill="#8da0b8"/><circle cx="154" cy="458" r="2.4" fill="#8da0b8"/><circle cx="286" cy="458" r="2.4" fill="#8da0b8"/>'
             '<path d="M300 380 C340 380 330 340 370 330 M300 396 C350 396 360 360 400 340" stroke="#0a0f15" stroke-width="4" fill="none"/><rect x="236" y="316" width="42" height="14" fill="#f3c84c" stroke="#111"/><path d="M240 320 l8 -4 l8 4z" fill="#111"/></g>')
    # ledger desk 430..630 x314..437
    b.append('<g>' + person_shadow(530, 442, 120, 10, .55) +
             '<rect x="430" y="326" width="200" height="104" fill="#1e1610" stroke="#5e4b3d" stroke-width="2"/><rect x="424" y="314" width="212" height="14" fill="url(#wood)" stroke="#7a6048" stroke-width="2"/><rect x="424" y="314" width="212" height="2" fill="#fff" opacity=".12"/>'
             '<rect x="440" y="340" width="86" height="80" fill="none" stroke="#0c0805" stroke-width="2"/><rect x="450" y="378" width="8" height="3" fill="#8f7040"/>'
             '<rect x="463" y="320" width="134" height="12" fill="#2e241d"/><rect x="465" y="296" width="130" height="30" fill="#e5dcc8" stroke="#8f7d60" transform="rotate(-1.5 530 311)"/>'
             '<g transform="rotate(-1.5 530 311)"><line x1="480" y1="306" x2="580" y2="306" stroke="#44382c" stroke-width="1.8"/><line x1="480" y1="314" x2="568" y2="314" stroke="#992b2b" stroke-width="1.8"/><line x1="480" y1="321" x2="574" y2="321" stroke="#44382c" stroke-width="1.8"/></g>'
             '<rect x="440" y="298" width="18" height="16" rx="3" fill="#cfd8e3"/><path d="M458 302 q8 2 0 8" stroke="#cfd8e3" stroke-width="2" fill="none"/><path d="M444 294 q4 -8 0 -14 M452 294 q4 -8 0 -14" stroke="#cfe3f5" stroke-width="1.6" fill="none" opacity=".3"><animate attributeName="opacity" values=".4;.05;.4" dur="3s" repeatCount="indefinite"/></path>'
             '<rect x="600" y="288" width="22" height="30" rx="3" fill="#1b2330" stroke="#475970"/><rect x="605" y="293" width="12" height="8" fill="#5ec2b7" opacity=".6"/><circle cx="611" cy="308" r="3" fill="#d9534f"/><rect x="608" y="272" width="3" height="18" fill="#8da0b8"/>'
             '<rect x="468" y="334" width="130" height="6" fill="#0a0705" opacity=".4"/></g>')
    # chair
    b.append('<g><rect x="520" y="416" width="60" height="10" rx="4" fill="#111820"/><rect x="546" y="426" width="8" height="34" fill="#0a0e13"/><path d="M500 470 H600" stroke="#0a0e13" stroke-width="5"/><rect x="528" y="372" width="44" height="46" rx="6" fill="#141b24" opacity=".0"/></g>')
    # vault 680..880 x202..382
    b.append('<g>' + person_shadow(780, 388, 120, 10, .6) +
             '<rect x="672" y="194" width="216" height="196" rx="8" fill="#0a0f15"/><rect x="680" y="202" width="200" height="180" rx="6" fill="url(#metal)" stroke="#5ec2b7" stroke-width="3"/><rect x="690" y="212" width="180" height="160" rx="4" fill="none" stroke="#0a0f15" stroke-width="3"/>'
             '<circle cx="780" cy="292" r="46" fill="#10161e" stroke="#2c3a4c" stroke-width="4"/><circle cx="780" cy="292" r="34" fill="#121821" stroke="#d4a353" stroke-width="3"/>'
             '<line x1="780" y1="268" x2="780" y2="316" stroke="#d4a353" stroke-width="3"/><line x1="756" y1="292" x2="804" y2="292" stroke="#d4a353" stroke-width="3"/><circle cx="780" cy="292" r="6" fill="#d4a353"/>'
             '<g stroke="#8da0b8" stroke-width="1.4" opacity=".7">' + "".join(f'<line x1="{780+38*__import__("math").cos(a*0.5236):.1f}" y1="{292+38*__import__("math").sin(a*0.5236):.1f}" x2="{780+43*__import__("math").cos(a*0.5236):.1f}" y2="{292+43*__import__("math").sin(a*0.5236):.1f}"/>' for a in range(12)) + '</g>'
             '<rect x="696" y="220" width="40" height="22" fill="#0a1216" stroke="#5ec2b7"/><text x="702" y="235" font-family="monospace" font-size="10" fill="#5ec2b7">-4°C</text><circle cx="850" cy="232" r="4" fill="#d9534f"><animate attributeName="opacity" values="1;.2;1" dur="1.4s" repeatCount="indefinite"/></circle>'
             '<rect x="698" y="344" width="14" height="22" rx="2" fill="#2a3644"/><rect x="848" y="344" width="14" height="22" rx="2" fill="#2a3644"/><path d="M686 380 q30 8 60 0" stroke="#9fd8ff" stroke-width="3" opacity=".12" fill="none" filter="url(#blur2)"/></g>')
    # snow / cold mist near vault, wall lamp
    b.append('<ellipse cx="780" cy="400" rx="140" ry="18" fill="#bfe8ff" opacity=".1" filter="url(#blur6)"><animate attributeName="opacity" values=".12;.04;.12" dur="5s" repeatCount="indefinite"/></ellipse>')
    b.append(dust(100, 40, 800, 360, 22, 41, "#9ff2e8", .35))
    b.append(finish())
    return svg(1000, 560, d, "".join(b))

if __name__ == "__main__":
    print("prof", write("rooms/prof_office.svg", prof_office()))
    print("security", write("rooms/security_room.svg", security()))
