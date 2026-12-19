#!/usr/bin/env python3
"""Compile builder-reference snippets with mock Arduino API; not mBlock's real transpiler."""
import itertools,json,re,subprocess,sys,tempfile
from pathlib import Path
root=Path(sys.argv[1]).resolve()
manifest=json.loads((root/'builder_configuration.json').read_text())
assert manifest['id']=='solkem_robotics_ir'
assert manifest['source']=='src/SolKemIR.h'
assert manifest['device']=='arduino_uno'
blocks={x['opcode']:x for x in manifest['blocks']}
assert len(blocks)==len(manifest['blocks'])==7
assert {x['category'] for x in blocks.values()}<= {x['name'] for x in manifest['categories']}
def render(name,**params):
 block=blocks['solkem_'+name]
 assert block['upload_transcode']['include']=='"src/SolKemIR.h"'
 code=block['upload_transcode']['code']
 for p in block['parameters']:
  key=p['name']; v=params.get(key,p['default'])
  code=code.replace('/*{'+key+'}*/',str(v))
 assert not re.search(r'/\*\{',code),code
 return code
cases=[]
for name,block in blocks.items():
 vals=[]
 for p in block['parameters']:
  choices=[o['value'] for o in p.get('options',[])] or [p['default']]
  assert p['default'] in choices
  if p.get('options'): assert len(choices)==len(set(choices))
  vals.append([(p['name'],v) for v in choices])
 for args in itertools.product(*vals):
  expr=render(name.removeprefix('solkem_'),**dict(args))
  cases.append(expr if block['shape']=='command' else '(void)('+expr+');')
keys=blocks['solkem_pressed']['parameters'][0]['options']
assert [x['value'] for x in keys]==list(range(21))
assert keys==blocks['solkem_remap']['parameters'][0]['options']
# Reference table independent of implementation, from DFRobot DFR0107 published command values.
cmds=[12,16,17,18,20,21,22,24,25,26,0,1,2,4,5,6,8,9,10,13,14]
with tempfile.TemporaryDirectory() as folder:
 f=Path(folder)/'generated.cpp'
 lines=[r'''
#include "SolKemIR.h"
#include <cassert>
#include <iostream>
uint8_t SREG=0x80; uint32_t fake_time=0;
bool fake_high=true; int active_pin=-1; void (*handler)()=nullptr;
void edge(uint32_t dt,bool h){fake_time+=dt;fake_high=h;if(handler)handler();}
void send(uint8_t c,uint8_t a=0,uint8_t b=255){
 uint32_t bits=uint32_t(a)|(uint32_t(b)<<8)|(uint32_t(c)<<16)|(uint32_t(uint8_t(~c))<<24);
 edge(20000,false);edge(9000,true);edge(4500,false);
 for(int i=0;i<32;i++){edge(560,true);edge((bits>>i)&1?1690:560,false);}
 edge(560,true);
}
void all_templates_compile(){''',*cases,'}', 'int main(){']
 lines.extend([render('begin',PIN=2),f"assert(!{render('received')});"])
 for k,cmd in enumerate(cmds):
  lines += [f'send({cmd});',f"assert({render('command')}=={cmd});",f"assert({render('address')}==0);"]
  for other in range(21):
   if other != k: lines.append('assert(!'+render('pressed',KEY=other)+');')
  lines += [f"assert({render('pressed',KEY=k)});",f"assert(!{render('pressed',KEY=k)});",
            f"assert(!{render('received')});",f"assert({render('command')}=={cmd});"]
  lines += [f'send({cmd});',f"assert({render('received')});",f"assert(!{render('received')});"]
 lines.extend([render('remap',KEY=1,COMMAND=77),'send(77);',f"assert({render('pressed',KEY=1)});",
 render('filter',ADDRESS=5),'send(77);',f"assert(!{render('received')});",
 'send(77,5,250);',f"assert({render('pressed',KEY=1)} && {render('address')}==5);",
 render('begin',PIN=3),'assert(active_pin==3);','send(16);',f"assert({render('pressed',KEY=1)});",
 'fake_time=0xffffef00U;send(16);fake_time+=300000; ',f"assert({render('received')});",
 'send(16);fake_time+=300001;',f"assert(!{render('received')});",
 'std::cout<<"PASS: all 21 automatic button mappings, nonmatching checks preserve event, matching check consumes once, any-signal, diagnostics, remap, filter, pins, expiry and wraparound.\\n";','}'])
 f.write_text('\n'.join(lines))
 exe=Path(folder)/'generated'
 subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-Werror','-O2','-I'+str(root/'src'),'-I'+str(root/'tests/mock'),str(f),'-o',str(exe)],check=True)
 print(f'PASS: all 7 block templates; {len(cases)} template/parameter combinations compiled against Arduino mock.',flush=True)
 subprocess.run([str(exe)],check=True)
