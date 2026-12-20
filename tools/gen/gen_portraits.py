"""Portrait generator for Ashen Hours (240x280 noir busts)."""
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "..", "web", "assets", "portraits")

def eye(cx, cy, skin_dark, iris="#1e293b", lid="#c99a78", rx=7.2, ry=4.2, begin="0s", dur="5.5s"):
    # eye with shadow socket, iris, highlight and animated eyelid (blink)
    return f'''
  <ellipse cx="{cx}" cy="{cy}" rx="{rx+4}" ry="{ry+4}" fill="{skin_dark}" opacity=".35"/>
  <ellipse cx="{cx}" cy="{cy}" rx="{rx}" ry="{ry}" fill="#e9edf2"/>
  <circle cx="{cx}" cy="{cy+0.3}" r="3.4" fill="{iris}"/>
  <circle cx="{cx}" cy="{cy+0.3}" r="1.5" fill="#05070a"/>
  <circle cx="{cx-1.2}" cy="{cy-1.2}" r="1" fill="#fff" opacity=".85"/>
  <ellipse cx="{cx}" cy="{cy-ry}" rx="{rx+1}" ry="0" fill="{lid}">
    <animate attributeName="ry" values="0;0;{ry+1.5};0;0" keyTimes="0;.92;.95;.98;1" dur="{dur}" begin="{begin}" repeatCount="indefinite"/>
    <animate attributeName="cy" values="{cy-ry};{cy-ry};{cy};{cy-ry};{cy-ry}" keyTimes="0;.92;.95;.98;1" dur="{dur}" begin="{begin}" repeatCount="indefinite"/>
  </ellipse>
  <path d="M{cx-rx-1} {cy-0.5} Q{cx} {cy-ry-3.2} {cx+rx+1} {cy-0.5}" fill="none" stroke="#1a1214" stroke-width="1.6" stroke-linecap="round"/>'''

def frame(key, bg1, bg2, accent, body, glow="#ffffff"):
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 240 280">
  <defs>
    <linearGradient id="{key}bg" x1="0" y1="0" x2="1" y2="1">
      <stop offset="0" stop-color="{bg1}"/><stop offset="1" stop-color="{bg2}"/>
    </linearGradient>
    <radialGradient id="{key}halo" cx="50%" cy="38%" r="55%">
      <stop offset="0" stop-color="{accent}" stop-opacity=".30"/><stop offset="1" stop-color="{accent}" stop-opacity="0"/>
    </radialGradient>
    <radialGradient id="{key}vig" cx="50%" cy="45%" r="75%">
      <stop offset=".55" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity=".78"/>
    </radialGradient>
    <linearGradient id="{key}blind" x1="0" y1="0" x2="0" y2="1">
      <stop offset="0" stop-color="{glow}" stop-opacity=".16"/><stop offset="1" stop-color="{glow}" stop-opacity="0"/>
    </linearGradient>
    <filter id="{key}grain" x="0" y="0" width="100%" height="100%">
      <feTurbulence type="fractalNoise" baseFrequency=".9" numOctaves="2" seed="7"/>
      <feColorMatrix values="0 0 0 0 1  0 0 0 0 1  0 0 0 0 1  0 0 0 .09 0"/>
    </filter>
    <filter id="{key}soft"><feGaussianBlur stdDeviation="2.2"/></filter>
    <clipPath id="{key}clip"><rect width="240" height="280"/></clipPath>
  </defs>
  <g clip-path="url(#{key}clip)">
  <rect width="240" height="280" fill="url(#{key}bg)"/>
  <!-- venetian blind light -->
  <g transform="skewY(-14)" opacity=".9">
    {''.join(f'<rect x="-20" y="{20+i*22}" width="300" height="8" fill="url(#{key}blind)"/>' for i in range(10))}
  </g>
  <rect width="240" height="280" fill="url(#{key}halo)"/>
  {body}
  <rect width="240" height="280" fill="url(#{key}vig)"/>
  <rect width="240" height="280" filter="url(#{key}grain)"/>
  </g>
</svg>'''

def shoulders(key, path, c1, c2, accent, extra=""):
    return f'''
  <g>
    <animateTransform attributeName="transform" type="translate" values="0 0;0 2.2;0 0" dur="4.8s" repeatCount="indefinite" calcMode="spline" keySplines=".4 0 .6 1;.4 0 .6 1"/>
    <linearGradient id="{key}cl" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="{c1}"/><stop offset="1" stop-color="{c2}"/></linearGradient>
    <path d="{path}" fill="url(#{key}cl)"/>
    <path d="{path}" fill="none" stroke="{accent}" stroke-width="1.6" opacity=".55"/>
    {extra}
  </g>'''

def head_common(key, sk, ear_y=128, hx=120, rx=42, ry=50, cy=126):
    sk1, sk2, sk3 = sk
    return f'''
  <radialGradient id="{key}skin" cx="42%" cy="38%" r="70%"><stop offset="0" stop-color="{sk1}"/><stop offset=".7" stop-color="{sk2}"/><stop offset="1" stop-color="{sk3}"/></radialGradient>
  <g>
  <ellipse cx="{hx-rx+1}" cy="{ear_y}" rx="7" ry="11" fill="{sk2}"/><ellipse cx="{hx+rx-1}" cy="{ear_y}" rx="7" ry="11" fill="{sk2}"/>
  <ellipse cx="{hx}" cy="{cy}" rx="{rx}" ry="{ry}" fill="url(#{key}skin)"/>
  </g>'''

def neck(sk, x=106, y=160, w=28, h=40):
    return f'''<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="9" fill="{sk[1]}"/>
  <path d="M{x} {y+16} Q{x+w/2} {y+38} {x+w} {y+16} L{x+w} {y+h} L{x} {y+h}Z" fill="#000" opacity=".28"/>'''

def face_lines(key, sk, mouth, brow_l, brow_r, nose=True, cheeks="#e09a8a"):
    return f'''
  <path d="M{brow_l}" fill="none" stroke="#17100f" stroke-width="3" stroke-linecap="round"/>
  <path d="M{brow_r}" fill="none" stroke="#17100f" stroke-width="3" stroke-linecap="round"/>
  <path d="M120 126 Q116 142 113 146 Q120 150 128 146" fill="none" stroke="{sk[2]}" stroke-width="2" opacity=".8" stroke-linecap="round"/>
  <ellipse cx="96" cy="146" rx="9" ry="6" fill="{cheeks}" opacity=".16"/><ellipse cx="144" cy="146" rx="9" ry="6" fill="{cheeks}" opacity=".16"/>
  <path d="{mouth}" fill="none" stroke="#6b3b33" stroke-width="2.4" stroke-linecap="round"/>
  <path d="M110 157 Q120 160 130 157" fill="none" stroke="#fff" stroke-width="1" opacity=".08"/>'''

def write(name, svg):
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, name + ".svg"), "w", encoding="utf-8") as f:
        f.write(svg)

# ---------------------------------------------------------------- ELENA
def elena():
    k = "el"; sk = ("#f0d2bb", "#dcb497", "#a97c64"); acc = "#d4a353"
    body = shoulders(k, "M24 280 C30 214 72 196 120 196 C168 196 210 214 216 280 Z", "#e8edf3", "#98a7b8", acc, f'''
    <path d="M82 200 L120 276 L158 200 L146 196 L120 236 L94 196Z" fill="#26303f"/>
    <path d="M96 198 L120 246 L144 198 L120 212Z" fill="#d6dde6"/>
    <path d="M30 262 C44 226 78 206 98 202" fill="none" stroke="#fff" stroke-width="2" opacity=".35"/>
    <rect x="156" y="226" width="26" height="15" rx="2" fill="#0f1620" stroke="{acc}" stroke-width="1.2"/>
    <rect x="159" y="229" width="8" height="8" fill="#5ec2b7" opacity=".8"/><line x1="170" y1="231" x2="179" y2="231" stroke="#7d8da1"/><line x1="170" y1="235" x2="177" y2="235" stroke="#7d8da1"/>
    <path d="M120 236 L108 276 M120 236 L132 276" stroke="#6b7c92" stroke-width="1" opacity=".5"/>
    ''')
    body += neck(sk)
    body += head_common(k, sk)
    body += f'''
  <path d="M68 132 C60 70 96 56 124 56 C158 56 182 78 172 134 C170 112 160 92 124 90 C92 90 76 110 68 132Z" fill="#2c1b18"/>
  <path d="M68 130 C60 160 62 188 76 200 L90 188 L82 138Z" fill="#1f1311"/>
  <path d="M172 130 C180 160 178 188 164 200 L150 188 L158 138Z" fill="#1f1311"/>
  <path d="M84 84 C100 70 130 66 156 80" fill="none" stroke="#6a4a3f" stroke-width="2" opacity=".6"/>
  {face_lines(k, sk, "M107 153 Q120 158 133 152", "88 109 Q100 103 112 108", "128 108 Q140 103 152 109")}
  {eye(102, 123, sk[2], "#3b2a22", "#dcb497")}
  {eye(138, 123, sk[2], "#3b2a22", "#dcb497", begin="0.04s")}
  <!-- glasses -->
  <rect x="86" y="113" width="32" height="20" rx="6" fill="#d4a353" opacity=".07" stroke="{acc}" stroke-width="2"/>
  <rect x="122" y="113" width="32" height="20" rx="6" fill="#d4a353" opacity=".07" stroke="{acc}" stroke-width="2"/>
  <line x1="118" y1="121" x2="122" y2="121" stroke="{acc}" stroke-width="2"/>
  <path d="M90 116 L100 116" stroke="#fff" stroke-width="1.5" opacity=".5"/>
  <path d="M82 120 L72 118 M158 120 L168 118" stroke="{acc}" stroke-width="1.6"/>
  <path d="M160 70 C176 90 178 120 168 140" stroke="{acc}" stroke-width="1.2" fill="none" opacity=".55"/>'''
    return frame(k, "#152235", "#0b1018", "#5ec2b7", body, "#a8d8ff")

# ---------------------------------------------------------------- KABIR
def kabir():
    k = "kb"; sk = ("#d9a885", "#bf8a68", "#845a42"); acc = "#d9534f"
    body = shoulders(k, "M20 280 C28 212 70 194 120 194 C170 194 212 212 220 280 Z", "#37424f", "#161c24", acc, '''
    <path d="M92 196 L120 262 L148 196Z" fill="#0f141a"/>
    <path d="M104 196 Q120 214 136 196" fill="none" stroke="#5a6676" stroke-width="2"/>
    <path d="M120 215 L120 280" stroke="#0a0d12" stroke-width="2"/>
    <path d="M24 270 C34 226 70 204 94 198" fill="none" stroke="#9fb0c4" stroke-width="2" opacity=".3"/>
    <circle cx="188" cy="236" r="6" fill="#d9534f" opacity=".85"><animate attributeName="opacity" values=".85;.2;.85" dur="2.2s" repeatCount="indefinite"/></circle>
    <rect x="52" y="222" width="30" height="17" rx="2" fill="#0f1620" stroke="#5ec2b7" stroke-width="1.2"/><rect x="55" y="225" width="10" height="9" fill="#5ec2b7" opacity=".6"/>
    ''')
    body += neck(sk, 105, 160, 30, 38)
    body += head_common(k, sk, 128, 120, 43, 50, 124)
    body += f'''
  <path d="M72 120 C66 66 98 54 124 54 C154 54 174 72 168 120 C162 98 150 84 124 84 C98 84 82 96 72 120Z" fill="#101116"/>
  <path d="M96 62 L90 84 M118 56 L116 82 M140 58 L150 82" stroke="#2a2d38" stroke-width="2.5" stroke-linecap="round"/>
  <path d="M82 76 C100 62 134 60 158 74" stroke="#3b3f52" stroke-width="2" fill="none" opacity=".7"/>
  <!-- stubble -->
  <path d="M88 152 Q120 186 152 152 Q152 170 120 178 Q88 170 88 152Z" fill="#1a1412" opacity=".28"/>
  {face_lines(k, sk, "M108 156 Q120 151 132 157", "86 114 Q98 109 112 116", "154 114 Q142 109 128 116", cheeks="#c46a5a")}
  {eye(101, 124, sk[2], "#1c130e", "#bf8a68", 7.0, 4.6, "1.1s", "6.3s")}
  {eye(139, 124, sk[2], "#1c130e", "#bf8a68", 7.0, 4.6, "1.14s", "6.3s")}
  <path d="M90 134 Q101 140 112 134 M128 134 Q139 140 150 134" stroke="#5c3a2c" stroke-width="2" fill="none" opacity=".35"/>
  <path d="M164 130 C172 150 168 172 156 184" stroke="{acc}" stroke-width="1.2" fill="none" opacity=".5"/>
  <!-- sweat bead -->
  <path d="M158 100 q3 5 0 8 q-3 -3 0 -8" fill="#b6e1ff" opacity=".6"><animate attributeName="opacity" values=".6;.1;.6" dur="3s" repeatCount="indefinite"/></path>'''
    return frame(k, "#2a1519", "#0b0d12", "#d9534f", body, "#ff9a8a")

# ---------------------------------------------------------------- NAIR
def nair():
    k = "nr"; sk = ("#d2a483", "#b88664", "#7e5640"); acc = "#d4a353"
    body = shoulders(k, "M22 280 C30 212 72 194 120 194 C168 194 210 212 218 280 Z", "#3a2a2d", "#17101a", acc, '''
    <path d="M90 196 L120 270 L150 196Z" fill="#e7e1d3"/>
    <path d="M104 196 L120 232 L136 196Z" fill="#7b1f2a"/>
    <path d="M115 214 L120 280 L125 214Z" fill="#5b1520"/>
    <path d="M66 204 L104 196 L120 270 L84 280Z" fill="#241a1d"/><path d="M174 204 L136 196 L120 270 L156 280Z" fill="#241a1d"/>
    <path d="M66 204 L84 280" stroke="#d4a353" stroke-width="1.4" opacity=".6"/><path d="M174 204 L156 280" stroke="#d4a353" stroke-width="1.4" opacity=".6"/>
    <circle cx="170" cy="228" r="5" fill="#d4a353"/><path d="M165 228 h10" stroke="#7c5619"/>
    <rect x="62" y="226" width="22" height="3" fill="#d4a353" opacity=".8" transform="rotate(-12 62 226)"/>
    ''')
    body += neck(sk, 106, 160, 28, 40)
    body += head_common(k, sk, 128, 120, 42, 50, 124)
    body += f'''
  <path d="M76 114 C74 66 100 58 124 58 C150 58 168 72 164 114 C156 94 142 86 120 86 C98 86 84 96 76 114Z" fill="url(#{k}hair)"/>
  <linearGradient id="{k}hair" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#c9d0da"/><stop offset="1" stop-color="#6c7686"/></linearGradient>
  <path d="M80 112 C78 128 80 138 84 146 L88 130Z" fill="#9aa4b3"/><path d="M160 112 C162 128 160 138 156 146 L152 130Z" fill="#9aa4b3"/>
  <!-- wrinkles -->
  <path d="M92 98 Q120 90 148 98" fill="none" stroke="{sk[2]}" stroke-width="1.2" opacity=".45"/>
  <path d="M98 160 Q108 170 120 171 Q132 170 142 160" fill="none" stroke="{sk[2]}" stroke-width="1.2" opacity=".35"/>
  <path d="M91 136 Q96 146 104 150 M149 136 Q144 146 136 150" fill="none" stroke="{sk[2]}" stroke-width="1.4" opacity=".4"/>
  {face_lines(k, sk, "M106 154 L134 153", "88 110 Q100 106 113 111", "127 111 Q140 106 152 110", cheeks="#b97a68")}
  {eye(102, 122, sk[2], "#22303c", "#b88664", 6.8, 3.9, "0.5s", "7s")}
  {eye(138, 122, sk[2], "#22303c", "#b88664", 6.8, 3.9, "0.54s", "7s")}
  <rect x="87" y="112" width="31" height="19" rx="3" fill="#d4a353" opacity=".06" stroke="{acc}" stroke-width="2.2"/>
  <rect x="122" y="112" width="31" height="19" rx="3" fill="#d4a353" opacity=".06" stroke="{acc}" stroke-width="2.2"/>
  <line x1="118" y1="120" x2="122" y2="120" stroke="{acc}" stroke-width="2"/>
  <path d="M92 116 L104 116" stroke="#fff" stroke-width="1.4" opacity=".4"/>
  <path d="M153 135 Q160 128 164 120" stroke="{acc}" stroke-width="1.2" fill="none" opacity=".5"/>'''
    return frame(k, "#2b2112", "#0d0b10", "#d4a353", body, "#ffd890")

# ---------------------------------------------------------------- MIRA
def mira():
    k = "mr"; sk = ("#ecc3a4", "#d4a07e", "#9a6b52"); acc = "#5ec2b7"
    body = shoulders(k, "M28 280 C34 214 76 198 120 198 C164 198 206 214 212 280 Z", "#2d4a50", "#0f1c22", acc, '''
    <path d="M86 200 Q120 232 154 200 L146 196 Q120 214 94 196Z" fill="#a9d6d1" opacity=".65"/>
    <path d="M70 214 Q60 250 64 280 L78 280 Q76 246 86 218Z" fill="#26373c"/>
    <path d="M170 214 Q180 250 176 280 L162 280 Q164 246 154 218Z" fill="#26373c"/>
    <circle cx="120" cy="238" r="7" fill="none" stroke="#d4a353" stroke-width="1.6"/><circle cx="120" cy="238" r="2" fill="#d4a353"/>
    <path d="M120 212 L120 231" stroke="#d4a353" stroke-width="1.2"/>
    <path d="M36 268 C46 232 76 210 96 204" fill="none" stroke="#bff0ea" stroke-width="2" opacity=".28"/>
    ''')
    body += neck(sk, 106, 162, 28, 38)
    body += head_common(k, sk, 128, 120, 41, 49, 125)
    body += f'''
  <linearGradient id="{k}hair" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#2b2433"/><stop offset="1" stop-color="#0d0a12"/></linearGradient>
  <path d="M72 132 C66 70 96 56 120 56 C150 56 170 72 168 132 C164 106 148 90 120 90 C92 90 76 108 72 132Z" fill="url(#{k}hair)"/>
  <path d="M72 128 C62 158 66 196 82 214 L92 200 L84 148Z" fill="url(#{k}hair)"/>
  <path d="M168 128 C178 158 174 196 158 214 L148 200 L156 148Z" fill="url(#{k}hair)"/>
  <path d="M120 60 C104 62 92 70 84 90" stroke="#5a4a70" stroke-width="2" fill="none" opacity=".6"/>
  <path d="M120 90 C108 96 96 108 92 124 C104 112 112 100 120 90Z" fill="#14101a"/>
  {face_lines(k, sk, "M108 153 Q120 159 132 153", "89 112 Q101 107 113 112", "127 112 Q139 107 151 112")}
  {eye(103, 123, sk[2], "#2a3a44", "#d4a07e", 7.2, 4.4, "2.2s", "5s")}
  {eye(137, 123, sk[2], "#2a3a44", "#d4a07e", 7.2, 4.4, "2.24s", "5s")}
  <path d="M92 118 L84 114 M148 118 L156 114" stroke="#1a1214" stroke-width="1.4"/>
  <circle cx="100" cy="158" r=".0" fill="none"/>
  <path d="M112 156 Q120 160 128 156 Q120 162 112 156Z" fill="#a4545a" opacity=".55"/>
  <circle cx="82" cy="132" r="2.4" fill="#d4a353"/><circle cx="158" cy="132" r="2.4" fill="#d4a353"/>'''
    return frame(k, "#0f2a2c", "#0a0c14", "#5ec2b7", body, "#9ff2e8")

# ---------------------------------------------------------------- DAS
def das():
    k = "ds"; sk = ("#c6906d", "#a87552", "#6f4630"); acc = "#60a5fa"
    body = shoulders(k, "M16 280 C24 212 68 194 120 194 C172 194 216 212 224 280 Z", "#27415f", "#0f1a2a", acc, '''
    <path d="M92 196 L120 236 L148 196 L136 192 L120 214 L104 192Z" fill="#d6dde6"/>
    <path d="M104 198 L120 232 L136 198 L130 262 L110 262Z" fill="#10151d"/>
    <rect x="50" y="216" width="32" height="40" rx="3" fill="#102033" stroke="#d4a353" stroke-width="1.4"/>
    <path d="M66 222 l4 8 h-8z" fill="#d4a353"/><rect x="56" y="238" width="20" height="2" fill="#9fb7d1"/><rect x="58" y="244" width="16" height="2" fill="#9fb7d1"/>
    <path d="M24 12" />
    <rect x="156" y="218" width="30" height="12" rx="2" fill="#0b1119" stroke="#60a5fa" stroke-width="1"/><circle cx="162" cy="224" r="2.4" fill="#d9534f"><animate attributeName="opacity" values="1;.2;1" dur="1.6s" repeatCount="indefinite"/></circle>
    <path d="M20 270 C30 228 64 204 90 198" fill="none" stroke="#9cc4f5" stroke-width="2" opacity=".3"/>
    <rect x="66" y="196" width="22" height="8" fill="#d4a353" opacity=".8" transform="rotate(-18 66 196)"/><rect x="152" y="196" width="22" height="8" fill="#d4a353" opacity=".8" transform="rotate(18 174 196)"/>
    ''')
    body += neck(sk, 105, 160, 30, 38)
    body += head_common(k, sk, 128, 120, 42, 49, 124)
    body += f'''
  <path d="M80 112 C82 100 90 96 120 96 C150 96 158 100 160 112 L170 108 C170 84 156 66 120 62 C84 66 70 84 70 108Z" fill="#0d1624"/>
  <path d="M74 78 C90 56 150 56 166 78 L170 94 L70 94Z" fill="url(#{k}cap)"/>
  <linearGradient id="{k}cap" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1f3350"/><stop offset="1" stop-color="#0d1624"/></linearGradient>
  <path d="M66 98 Q120 112 174 98 L174 106 Q120 120 66 106Z" fill="#0b121d"/>
  <path d="M104 78 l16 -12 l16 12 l-6 10 h-20z" fill="#d4a353" opacity=".9"/><circle cx="120" cy="80" r="4" fill="#7c5619"/>
  <path d="M88 160 Q120 192 152 160 Q150 176 120 184 Q90 176 88 160Z" fill="#14100e" opacity=".22"/>
  <path d="M100 148 Q120 142 140 148 Q132 152 120 152 Q108 152 100 148Z" fill="#14100e" opacity=".85"/>
  {face_lines(k, sk, "M108 160 Q120 163 132 160", "88 114 Q100 109 113 114", "127 114 Q140 109 152 114", cheeks="#b06c55")}
  {eye(102, 124, sk[2], "#1c130e", "#a87552", 6.8, 4.1, "3.1s", "6.8s")}
  {eye(138, 124, sk[2], "#1c130e", "#a87552", 6.8, 4.1, "3.14s", "6.8s")}
  <path d="M90 134 Q102 140 114 134 M126 134 Q138 140 150 134" stroke="#4e3022" stroke-width="2" fill="none" opacity=".4"/>
  <path d="M160 120 C166 140 160 160 150 172" stroke="{acc}" stroke-width="1.2" fill="none" opacity=".5"/>'''
    return frame(k, "#0f1f38", "#080b12", "#60a5fa", body, "#9cc4ff")

if __name__ == "__main__":
    for n, f in [("elena", elena), ("kabir", kabir), ("prof_nair", nair), ("mira", mira), ("officer_das", das)]:
        write(n, f())
    print("portraits ok")
