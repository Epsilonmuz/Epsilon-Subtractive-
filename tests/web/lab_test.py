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
            # DYNAMIC on the HARSH band: it should ride the cut live
            dyn = await pg.evaluate("""(async()=>{const i=P.bands.findIndex(b=>Math.abs(b.freq-3150)<350);if(i<0)return 0;
               P.bands[i].dyn=true;P.bands[i].thr=-50;changed();await new Promise(r=>setTimeout(r,1200));return live[i]})()""")
            # LISTEN on band 3 + help panel
            await pg.evaluate("P.listen=2;changed()"); await pg.wait_for_timeout(700)
            if OUT: await pg.screenshot(path=os.path.join(OUT, f"lab_{name}_listen.png"), full_page=not mob)
            listen_ok = await pg.evaluate("listenGain.gain.value>0.9 && wetGain.gain.value<0.1")
            await pg.evaluate("P.listen=-1;changed()"); await pg.wait_for_timeout(300)
            await pg.click("#helpBtn"); await pg.wait_for_timeout(300)
            rows = await pg.evaluate("document.querySelectorAll('#hzList .hz').length")
            inst = await pg.evaluate("document.querySelector('#hzList').textContent.includes('808')")
            if OUT: await pg.screenshot(path=os.path.join(OUT, f"lab_{name}_help.png"))
            await pg.click("#closeHelp")
            boxy = any(abs(x["f"] - 480) < 80 and x["c"] < -1 for x in bands)
            harsh = any(abs(x["f"] - 3150) < 350 and x["c"] < -1 for x in bands)
            for ok, what in [(boxy, "BOXY cut"), (harsh, "HARSH cut"), (dyn < -0.5, f"DYNAMIC rides the cut ({dyn:.1f} dB)"),
                             (listen_ok, "LISTEN isolates the band"), (rows == 10 and inst, "HELP lists 10 sound properties with instruments"),
                             (not errs, "no JS errors " + "; ".join(errs))]:
                print(("ok:   " if ok else "FAIL: ") + name + " " + what); fails += 0 if ok else 1
            if OUT: await pg.screenshot(path=os.path.join(OUT, f"lab_{name}.png"), full_page=True)
        await b.close()
    print("ALL WEB LAB TESTS PASSED" if not fails else f"{fails} WEB LAB FAILURE(S)")
    sys.exit(1 if fails else 0)
asyncio.run(main())
