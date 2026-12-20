"""Regenerate every illustrated asset: python tools/gen/gen_assets.py"""
import gen_portraits, gen_rooms_a, gen_rooms_b, gen_rooms_c, gen_misc
from artlib import write
for n, f in [("elena", gen_portraits.elena), ("kabir", gen_portraits.kabir), ("prof_nair", gen_portraits.nair), ("mira", gen_portraits.mira), ("officer_das", gen_portraits.das)]:
    gen_portraits.write(n, f())
write("rooms/lab_302.svg", gen_rooms_a.lab()); write("rooms/library.svg", gen_rooms_b.library()); write("rooms/hostel.svg", gen_rooms_b.hostel())
write("rooms/prof_office.svg", gen_rooms_c.prof_office()); write("rooms/security_room.svg", gen_rooms_c.security())
write("map/campus.svg", gen_misc.campus()); write("ui/menu_bg.svg", gen_misc.menu_bg()); write("ui/briefing_victim.svg", gen_misc.victim())
print("all assets regenerated")
