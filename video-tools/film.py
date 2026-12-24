import subprocess,sys,os,json,numpy as np,cv2
from ex import *
from playwright.sync_api import sync_playwright
C=os.path.dirname(os.path.abspath(__file__));DUR=17.0;H90=math.pi/2
def win(t,a,b,f=.3): return ss(a,a+f,t)*(1-ss(b-f,b,t))
S1=lambda t:ss(.8,2.2,t)*(1-ss(2.6,3.7,t));S2=lambda t:ss(4.7,6.5,t)*(1-ss(8.1,9.3,t));S3=lambda t:ss(10,11.3,t)*(1-ss(13.3,14.4,t))
R=lambda t:max(S1(t),S2(t),S3(t));G=lambda s:ss(.2,.9,s)
path=lambda t,a,b,c,d:a+(b-a)*ss(3.6,4.8,t)+(c-b)*ss(9.2,10.4,t)+(d-c)*ss(11.7,13.1,t)
SQ=(.56,.04);LG=(.95,-.12);ST=(4.6,1.45,.84,0)
def f_agachamento(t): s=R(t);g=G(s);return squat(s),(path(t,0,H90,.77,2.22),)+ST,SQ,(g,0,0,0,g),(1,1)
def f_sumo(t): s=R(t);g=G(s);return sumo(s),(path(t,0,.95,.35,2.35),)+ST,SQ,(.55*g,g,0,0,.9*g),(1,1)
def f_afundo(t):
    s=max(ss(1.7,2.6,t)*(1-ss(2.9,3.8,t)),S2(t),S3(t));g=G(s);return lunge(s,ss(.7,1.7,t)*.999 if t<1.7 else 1),(path(t,.55,H90,.75,2.2),4.9,1.45,.80,-.12),LG,(g,0,0,0,g),(.0,1)
def f_ponte(t): s=R(t);g=G(s);return bridge(s),(path(t,.95,H90,1.35,.85),4.1,1.35,.33,-.05),LG,(0,0,g,0,g),(1,1)
def f_panturrilha(t):
    s=max(ss(.8,1.7,t)*(1-ss(2.3,3.6,t)),ss(4.7,5.8,t)*(1-ss(6.8,9.2,t)),S3(t));z=0;return calf(s),(path(t,.5,H90,2.45,2.7),mix(4.6,3.3,z),1.45-.35*z,mix(.84,.52,z),0),SQ,(0,0,0,G(s),0),(1,1)
def f_salto(t):
    s=p=l=0
    for t0,hold in((.8,0),(4.6,0),(7.1,0),(10.0,2.3)):
        u=t-t0
        if u<0 or u>2.95+hold:continue
        if u<1.05+hold:s=.85*ss(0,1.0,u)
        else:
            u-=hold
            s=.85*(1-ss(1.05,1.30,u)) if u<1.30 else (0 if u<1.76 else .60*ss(1.76,2.08,u)*(1-ss(2.15,2.95,u)))
            p=.7*ss(1.18,1.32,u)*(1-ss(1.74,1.90,u));x=(u-1.30)/.46;l=.24*4*x*(1-x) if 0<x<1 else 0
    g=G(s/.85*.9+.0);g=max(g,min(1,p*1.6));return squat(s,p,l),(path(t,.45,H90,.77,2.22),5.0,1.45,.93,0),SQ,(g,0,0,min(1,p*1.6),g),(1,1)
E={
'agachamento':(f_agachamento,'Agachamento',['Pés na largura dos ombros, pontas um pouco para fora','Leve o quadril para trás, com as costas retas','Calcanhares no chão o tempo todo','Trabalha principalmente coxas e glúteos'],('Quadríceps','q0',-1),('Glúteos','g',1),'4 séries de 15 repetições','Está começando? Coloque uma cadeira atrás, sente e levante.',7.6),
'agachamento-sumo':(f_sumo,'Agachamento sumô',['Pés bem afastados, pontas para fora','Desça com o tronco firme e o peito aberto','Joelhos na direção da ponta dos pés','Trabalha coxas, parte interna e glúteos'],('Adutores','a0',-1),('Glúteos','g',1),'3 séries de 15 repetições','Está começando? Desça só até onde for confortável.',2.4),
'afundo':(f_afundo,'Afundo',['Dê um passo à frente e desça','Dobre os dois joelhos até perto de 90 graus','Tronco reto, calcanhar da frente no chão','Trabalha principalmente coxas e glúteos'],('Quadríceps','q1',-1),('Glúteos','g',1),'3 séries de 12 por perna','Falta equilíbrio? Apoie a mão na parede.',7.6),
'elevacao-de-quadril':(f_ponte,'Elevação de quadril',['Deite de costas, com os joelhos dobrados','Suba até alinhar ombros, quadril e joelhos','Segure um segundo, sem arquear as costas','Trabalha glúteos e parte de trás da coxa'],('Glúteos','g',1),('Posterior da coxa','h1',-1),'4 séries de 15 a 20 repetições','Suba só até onde conseguir manter as costas firmes.',7.6),
'panturrilha':(f_panturrilha,'Elevação de panturrilha',['Pés na largura do quadril','Suba na ponta dos pés','Desça devagar, contando até três','Trabalha as panturrilhas'],('Panturrilha','c1',-1),None,'4 séries de 20 repetições','Falta equilíbrio? Apoie a mão na parede.',6.4),
'agachamento-com-salto':(f_salto,'Agachamento com salto',['Comece como no agachamento comum','Desça e salte, com a força das pernas','Caia na ponta dos pés e dobre os joelhos','Trabalha coxas, glúteos e panturrilhas'],('Quadríceps','q0',-1),('Glúteos','g',1),'3 séries de 12 repetições','Dor no joelho? Faça o agachamento comum, sem salto.',6.13)}
def layers(k):
    _,ti,c,l1,l2,se,tip,_p=E[k];h=open(C+'/tx.html').read();h=h[:h.index('<div class=l id=head>')].replace('.p{','.t{white-space:nowrap}.p{')
    h+=f'<div class=l id=head><div class=chip>Treino de pernas</div><div class=t><span id=ti>{ti}</span></div><div class=b>Fit em Conta</div></div>'+''.join(f'<div class=l id=c{i+1}><div class=c>{x}</div></div>' for i,x in enumerate(c))+f'<div class=l id=end><div class=e><b>{se}</b><p>{tip}</p><p class=u>Treino completo no blog<br>Fit em Conta</p></div></div>'
    for n,l in(('l1',l1),('l2',l2)):
        if l:h+=f'<div class=l id={n}><span class=p id={n}s>{l[0]}</span></div>'
    open(C+'/_t.html','w').write(h);out={}
    with sync_playwright() as p:
        b=p.chromium.launch(executable_path='/usr/bin/google-chrome',args=['--no-sandbox','--allow-file-access-from-files']);g=b.new_page(viewport={'width':1080,'height':1920});g.goto(f'file://{C}/_t.html');g.evaluate('document.fonts.ready')
        for i in['head','c1','c2','c3','c4','end','l1','l2']:
            if not g.query_selector('#'+i):continue
            g.evaluate(f"document.querySelectorAll('.l').forEach(e=>e.classList.toggle('on',e.id=='{i}'));const s=document.getElementById('ti');let z=124;while(s.offsetWidth>940&&z>40){{z-=2;s.parentElement.style.fontSize=z+'px'}}");g.wait_for_timeout(120)
            out[i]=cv2.imdecode(np.frombuffer((g.locator(f'#{i}s') if i in('l1','l2') else g).screenshot(omit_background=True),np.uint8),-1)
        b.close()
    return out
def bb(im): ys,xs=np.where(im[...,3]>0);return ys.min(),ys.max()+1,xs.min(),xs.max()+1
def paste(f,L,B,k,a,x=0,y=0,at=None):
    if a<=.003 or k not in L:return
    y0,y1,x0,x1=B[k];im=L[k][y0:y1,x0:x1];Y=y0+int(round(y));X=x0+int(round(x))
    if at:X,Y=at
    r=f[Y:Y+y1-y0,X:X+x1-x0];al=im[...,3:].astype(np.float32)*(a/255);r[:]=(r*(1-al)+im[...,2::-1]*al).astype(np.uint8)
def glow(f,pts,a,col=(127,240,195),w=9):
    if a<=.01:return
    q=np.array(pts);x0,y0=np.maximum(q.min(0).astype(int)-90,0);x1,y1=q.max(0).astype(int)+90;r=f[y0:y1,x0:x1]
    m=np.zeros(r.shape[:2],np.uint8);cv2.polylines(m,[((q-[x0,y0])*16).astype(np.int32)],False,255,w,cv2.LINE_AA,4)
    h=cv2.GaussianBlur(cv2.resize(m,None,fx=.25,fy=.25),(0,0),5);h=cv2.resize(h,(m.shape[1],m.shape[0]));k=np.minimum(1,(m/255.+h/255.*.9))[...,None]*a;r[:]=(r*(1-k)+np.array(col)*k).astype(np.uint8)
def anchor(P,c):
    i=int(c[1]) if len(c)>1 else 1;h,k,a=P['hip'][i],P['knee'][i],P['ank'][i];fw=V(0,-P['up'][2],P['up'][1]);mid=(h+a)/2;ft=k-mid;th=nrm(k-h);ft=nrm(ft-th*ft.dot(th)) if np.linalg.norm(ft)>.01 else V(0,0,1)
    if c[0]=='q':return mix(h,k,.62)+ft*.05
    if c[0]=='a':return mix(h,k,.55)+V(.05 if i==0 else -.05,0,0)
    if c[0]=='h':return mix(h,k,.55)-ft*.06
    if c[0]=='c':return mix(k,a,.3)-V(0,0,.05)
    return P['pel']-fw*.12-P['up']*.05+V(.07,0,0)
def label(f,L,B,k,a,p,side):
    if a<=.01:return
    y0,y1,x0,x1=B[k];w=x1-x0;h=y1-y0;tx=60 if side<0 else 1020-w;ty=int(max(300,p[1]-300));e=(tx+w//2,ty+h);p=(int(p[0]),int(p[1]));o=f.copy();cv2.line(o,e,p,(255,190,120),4,cv2.LINE_AA);cv2.circle(o,p,11,(255,255,255),-1,cv2.LINE_AA);cv2.addWeighted(o,a,f,1-a,0,f);paste(f,L,B,k,a,at=(tx,ty))
def marks(f,k,P,cam,t,L,B):
    pj=lambda q:proj(q,cam);x=E[k]
    if k in('agachamento','agachamento-sumo','agachamento-com-salto'):
        for i in(0,1):glow(f,[pj(P['ank'][i]+P['ff'][i]*z-V(0,.08,0)) for z in(-.08,.2)],win(t,.5,3.7) if k!='agachamento-com-salto' else win(t,.4,1.8),w=11)
    a=win(t,4.7,9.2,.4)
    if k in('agachamento','afundo'):glow(f,[pj(P['pel']+P['up']*.44),pj(P['pel']),pj(P['knee'][1]),pj(P['ank'][1])],a)
    if k=='elevacao-de-quadril':glow(f,[pj(P['pel']+P['up']*.44),pj(P['pel']),pj(P['knee'][1])],win(t,5.6,8.6,.5))
    if k=='agachamento-sumo':
        for i in(0,1):glow(f,[pj(P['knee'][i]),pj(P['ank'][i]),pj(P['ank'][i]+P['ff'][i]*.2-V(0,.05,0))],a)
    label(f,L,B,'l1',win(t,11.0,12.1 if x[4] else 13.3),pj(anchor(P,x[3][1])),x[3][2])
    if x[4]:label(f,L,B,'l2',win(t,12.4,13.4),pj(anchor(P,x[4][1])),x[4][2])
def texts(f,t,L,B):
    en=ss(14.4,14.9,t)
    if en>0:cv2.convertScaleAbs(f,f,1-.80*en,0)
    paste(f,L,B,'head',ss(.05,.45,t)*(1-en))
    for k,a,b in(('c1',.5,4.0),('c2',4.4,6.9),('c3',7.0,9.4),('c4',10.2,14.3)):paste(f,L,B,k,win(t,a,b),0,18*(1-ss(a,a+.35,t)))
    paste(f,L,B,'end',ss(14.6,15.1,t))
N=720*1280*3
def frames(k,ts):
    st=[E[k][0](min(t,14.6)) for t in ts];ln=[line(P,c,m,g,w) for P,c,m,g,w in st];u={i for i in range(len(ln)) if i==0 or ln[i]!=ln[i-1]}
    open(f'/tmp/_{k}.in','w').write('\n'.join(ln[i] for i in sorted(u))+'\n');p=subprocess.Popen([C+'/r2'],stdin=open(f'/tmp/_{k}.in'),stdout=subprocess.PIPE)
    for i in range(len(ts)):
        if i in u:im=cv2.resize(np.frombuffer(p.stdout.read(N),np.uint8).reshape(1280,720,3),(1080,1920),interpolation=cv2.INTER_CUBIC)
        yield im.copy(),st[i][0],st[i][1],ts[i]
def enc(o,w,h,crf,vf): return subprocess.Popen(f'ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s {w}x{h} -r 30 -i - {vf} -c:v libx264 -preset veryfast -crf {crf} -pix_fmt yuv420p -movflags +faststart {o}'.split(),stdin=subprocess.PIPE)
if __name__=='__main__':
    k=sys.argv[1];L=layers(k);B={a:bb(b) for a,b in L.items()}
    if len(sys.argv)>2:
        r=[]
        for f,P,c,t in frames(k,[float(x) for x in sys.argv[2:]]):marks(f,k,P,c,t,L,B);texts(f,t,L,B);r.append(cv2.resize(f,None,fx=.27,fy=.27,interpolation=cv2.INTER_AREA))
        cv2.imwrite(f's_{k}.jpg',np.hstack(r)[:,:,::-1])
    else:
        os.makedirs('saida',exist_ok=True);a=enc(f'saida/{k}.tmp.mp4',1080,1920,18,'');b=enc(f'saida/{k}-site.tmp.mp4',1080,1350,26,'-vf scale=640:800');pt=E[k][7]
        for f,P,c,t in frames(k,[i/30 for i in range(int(DUR*30))]):
            marks(f,k,P,c,t,L,B)
            if t<14.35:b.stdin.write(f[240:1590].tobytes())
            if abs(t-pt)<1/60:cv2.imwrite(f'saida/{k}.jpg',cv2.resize(f[240:1590],(640,800),interpolation=cv2.INTER_AREA)[:,:,::-1],[1,82])
            texts(f,t,L,B);a.stdin.write(f.tobytes())
        for e,n in((a,k),(b,k+'-site')):
            e.stdin.close()
            if e.wait()==0:os.rename(f'saida/{n}.tmp.mp4',f'saida/{n}.mp4')
        print(k,'ok',flush=True)
