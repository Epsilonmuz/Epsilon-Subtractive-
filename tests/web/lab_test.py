# Web Lab test: headless Chrome at desktop and iPhone size. Plays the demo, presses FIND HOT SPOTS,
# checks that BOXY (~480 Hz) and HARSH (~3.15 kHz) get cut and that no JS error happens.
import asyncio, os, sys
from playwright.async_api import async_playwright
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = sys.argv[1] if len(sys.argv) > 1 else None
async def main():
    fails = 0
    async with async_playwright() as p:
        b = await p.chromium.launch(args=["--autoplay-policy=no-user-gesture-required"])
        for name, vp, mob in [("desktop", {"width": 1200, "height": 900}, False), ("phone", {"width": 430, "height": 932}, True)]:
            errs = []
            pg = await b.new_page(viewport=vp, is_mobile=mob, has_touch=mob)
            pg.on("pageerror", lambda e: errs.append(str(e)))
            pg.on("console", lambda m: errs.append(m.text) if m.type == "error" else None)
            await pg.goto("file://" + os.path.join(ROOT, "docs", "index.html"))
            await pg.click("#play"); await pg.wait_for_timeout(3500)
            await pg.click("#find"); await pg.wait_for_timeout(800)
            bands = await pg.evaluate("P.bands.map(b=>({f:b.freq,c:b.cut}))")
            boxy = any(abs(x["f"] - 480) < 80 and x["c"] < -1 for x in bands)
            harsh = any(abs(x["f"] - 3150) < 350 and x["c"] < -1 for x in bands)
            for ok, what in [(boxy, "BOXY cut"), (harsh, "HARSH cut"), (not errs, "no JS errors " + "; ".join(errs))]:
                print(("ok:   " if ok else "FAIL: ") + name + " " + what); fails += 0 if ok else 1
            if OUT: await pg.screenshot(path=os.path.join(OUT, f"lab_{name}.png"), full_page=True)
        await b.close()
    print("ALL WEB LAB TESTS PASSED" if not fails else f"{fails} WEB LAB FAILURE(S)")
    sys.exit(1 if fails else 0)
asyncio.run(main())
