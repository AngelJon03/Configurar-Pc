"""Generate the three clients' offline resources from the shared catalog."""
from pathlib import Path
import base64,json,subprocess
from PIL import Image
dist=Path('dist')
assets=dist/'assets'
assets.mkdir(parents=True,exist_ok=True)
html=Path('index.html').read_text()
image=Path('hardware.webp').read_bytes()
(dist/'RigLab.html').write_text(html.replace('hardware.webp','data:image/webp;base64,'+base64.b64encode(image).decode()))
(assets/'hardware.webp').write_bytes(image)
js=html[html.index('const names='):html.index('let picks')]+html[html.index('function detail'):html.index('function card')]
js+="""
console.log(JSON.stringify(names.map((name,i)=>({name,parts:catalog[i].map((p,j)=>({
 label:p[1]+' · '+detail(i,p),value:Number(p[2]||0),watts:Number(p[3]||0),
 image:[p[0]=='AMD'?0:1,p[0]=='AMD Radeon'?3:2,4,5,6,7,8,-1][i]
}))}))))
"""
data=subprocess.check_output(['node','-e',js])
(assets/'catalog.json').write_bytes(data)
cats=json.loads(data)
def wide(s):return 'L'+json.dumps(s,ensure_ascii=False)
with (dist/'catalog.h').open('w') as f:
 print('typedef struct {LPCWSTR label; double value; int watts,image;} Part;',file=f)
 print('static LPCWSTR categories[]={'+','.join(wide(c['name']) for c in cats)+'};',file=f)
 print('static const Part parts[8][%d]={'%(1+max(len(c['parts']) for c in cats)),file=f)
 for c in cats:
  print('{',file=f)
  for p in c['parts']:
   print('{%s,%s,%d,%d},'%(wide(p['label']),p['value'],p['watts'],p['image']),file=f)
  print('},',file=f)
 print('};',file=f)
Image.open('hardware.webp').convert('RGB').resize((360,360)).save(dist/'parts.bmp')
