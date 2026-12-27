from pathlib import Path
from playwright.sync_api import sync_playwright
with sync_playwright() as pw:
    b=pw.chromium.launch(executable_path="/usr/bin/chromium",args=['--no-sandbox'])
    p=b.new_page()
    p.set_default_timeout(2000)
    p.on('pageerror',lambda err: print(err))
    p.goto('http://127.0.0.1:8765/dist/RigLab.html')
    p.screenshot(path='/tmp/s.png',full_page=True)
    p.click('#theme')
    p.reload()
    assert p.locator('html.blue').count()==1
    p.click('#theme')
    assert p.locator('html.blue').count()==0
    cards=p.locator('#parts button')
    print(p.evaluate('catalog.map(c=>c.length)'))
    for i in range(8):
        cards.nth(i).click()
        p.locator('#options button').nth(16 if i==1 else 1).click()
    assert 'debajo' in p.inner_text('#power')
    before=p.inner_text('#games')
    p.click('text=4K')
    assert before!=p.inner_text('#games')
    p.select_option('#quality','.77')
    p.reload()
    assert '5500' in cards.first.inner_text()
    with p.expect_download() as dl:
        p.click('#save')
    assert '5500' in dl.value.path().read_text()
    p.click('#reset')
    p.set_viewport_size({'width':375,'height':800})
    assert p.evaluate('document.documentElement.scrollWidth<=375')
    cards.first.click()
    p.fill('input','intel')
    assert p.locator('#options button').count()==7
    b.close()
