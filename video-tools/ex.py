import numpy as np, math
V=lambda *a:np.array(a,float)
def ss(a,b,x): t=min(1,max(0,(x-a)/(b-a)));return t*t*(3-2*t)
def mix(a,b,t): return a+(b-a)*t
def nrm(a): return a/np.linalg.norm(a)
def ik(a,b,l1,l2,pole):
    d=b-a;L=min(np.linalg.norm(d),l1+l2-1e-4);n=nrm(d);x=(l1*l1-l2*l2+L*L)/(2*L);h=math.sqrt(max(l1*l1-x*x,0));return a+n*x+nrm(pole-n*pole.dot(n))*h
SX=(-1,1)
def foot(x,z,out,pitch,lift=0):
    "ponta do pe fixa no chao; pitch levanta o calcanhar"
    f=V(math.sin(out)*np.sign(x),0,math.cos(out));B=V(x,0,z)+f*.13;fp=f*math.cos(pitch)-V(0,1,0)*math.sin(pitch);u=V(0,1,0)*math.cos(pitch)+f*math.sin(pitch)
    return B-fp*.13+u*.085+V(0,lift,0),fp
def torso(pel,lean,hl=None):
    up=V(0,math.cos(lean),math.sin(lean));hl=lean*.35 if hl is None else hl;return dict(pel=pel,up=up,nk=pel+up*.47,hu=V(0,math.cos(hl),math.sin(hl)))
def legs(P,ank,ff,poles):
    P['hip']=[P['pel']+V(s*.092,0,0) for s in SX];P['ank']=ank;P['ff']=ff;P['knee']=[ik(P['hip'][i],ank[i],.44,.43,poles[i]) for i in(0,1)]
def shoulders(P): P['sh']=[P['pel']+P['up']*.445+V(s*.178,0,0) for s in SX]
def arms_fwd(P,s):
    shoulders(P);P['elb'],P['wri'],P['hand']=[],[],[]
    for i,x in enumerate(SX):
        t=mix(.10,1.5,ss(0,.8,s));e=P['sh'][i]+nrm(V(x*mix(.20,.02,s),-math.cos(t),math.sin(t)))*.285;t2=t+mix(.22,.10,s);d=nrm(V(x*mix(.03,-.10,s),-math.cos(t2),math.sin(t2)));w=e+d*.25
        P['elb'].append(e);P['wri'].append(w);P['hand'].append(w+d*.105)
def arms_ik(P,tgt,pole,hd):
    shoulders(P);fw=V(0,-P['up'][2],P['up'][1]);L=lambda v,x:V(x*v[0],0,0)+P['up']*v[1]+fw*v[2];P['elb'],P['wri'],P['hand']=[],[],[]
    for i,x in enumerate(SX):
        w=P['pel']+L(tgt,x);P['elb'].append(ik(P['sh'][i],w,.285,.25,L(pole,x)));P['wri'].append(w);P['hand'].append(w+nrm(L(hd,x))*.095)
def squat(s,pitch=0,lift=0):
    f=[foot(x*.185,-.04,.36,pitch,lift) for x in SX];dy=f[0][0][1]-.085
    P=torso(V(0,mix(.937,.475,s)+dy,mix(-.02,-.30,s)+.05*ss(0,.5,pitch)),mix(.03,.72,s));legs(P,[a for a,_ in f],[b for _,b in f],[V(x*.42,0,1) for x in SX]);arms_fwd(P,s);return P
def sumo(s):
    f=[foot(x*.40,-.03,.72,0) for x in SX];P=torso(V(0,mix(.885,.545,s),mix(-.02,-.13,s)),mix(.03,.30,s));legs(P,[a for a,_ in f],[b for _,b in f],[V(x*.95,0,1) for x in SX]);arms_ik(P,(.028,.34,.225),(.7,-1,.1),(-.10,1,.25));return P
def calf(s):
    f=[foot(x*.10,-.04,.10,.68*s) for x in SX];P=torso(V(0,.945+f[0][0][1]-.085,mix(-.03,.035,s)),.03);legs(P,[a for a,_ in f],[b for _,b in f],[V(0,0,1)]*2);arms_fwd(P,0);return P
def lunge(s,k):
    "k: 0 em pe, 1 passo dado"
    b,bf=foot(-.10,-.757,.06,mix(0,mix(.62,.96,s),k));u=ss(0,1,k);a,af=foot(.10,mix(-.757,.38,u),.06,-.25*math.sin(math.pi*k)*(k>.5),.10*math.sin(math.pi*k))
    hy=mix(.937,mix(.755,.515,s),ss(0,1,k));P=torso(V(0,hy,mix(-.735,mix(-.10,-.06,s),u)),mix(.03,.06,s));legs(P,[b,a],[bf,af],[V(-.05,0,1),V(.05,0,1)]);arms_ik(P,(.172,.055,.045),(1,.0,-.75),(-.35,-.5,.8));return P
def bridge(s):
    be=mix(.0,.470,s);le=-(math.pi/2+be);up=V(0,math.cos(le),math.sin(le));S=V(0,.118,-.445);P=torso(S-up*.445,le,-1.60);an=[V(x*.115,.085,.344) for x in SX];legs(P,an,[V(x*.08,0,.997) for x in SX],[V(x*.05,1,.2) for x in SX]);shoulders(P);P['elb'],P['wri'],P['hand']=[],[],[]
    for i,x in enumerate(SX):
        e=P['sh'][i]+nrm(V(x*.32,-.22,.92))*.285;w=e+nrm(V(x*.05,-.06,1))*.25;P['elb'].append(e);P['wri'].append(w);P['hand'].append(w+V(0,-.004,.1))
    return P
def line(P,cam,mat,g,lw=(1,1)):
    v=[P['pel'],P['up'],P['nk'],P['hu']]
    for k in('hip','knee','ank','ff','sh','elb','wri','hand'):v+=P[k]
    return ' '.join('%.4f'%x for x in list(cam)+list(mat)+list(g)+list(lw)+[c for p in v for c in p])
def proj(p,cam):
    az,ds,cy,ty,tz=cam;C=V(math.sin(az)*ds,cy,tz+math.cos(az)*ds);F=nrm(V(0,ty,tz)-C);R=nrm(np.cross(F,V(0,1,0)));U=np.cross(R,F);q=p-C;z=q.dot(F);return np.array([360+1900*q.dot(R)/z,610-1900*q.dot(U)/z])*1.5
