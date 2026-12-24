// Boneco original do Fit em Conta: raymarching de campos de distancia
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <string.h>
typedef struct{float x,y,z;}V;
#define W 720
#define H 1280
static inline V v(float x,float y,float z){V a={x,y,z};return a;}
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V nrm(V a){return mul(a,1.f/(len(a)+1e-9f));}
static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static inline float ss(float a,float b,float x){float t=cl((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static inline float smin(float a,float b,float k){float h=fmaxf(k-fabsf(a-b),0)/k;return fminf(a,b)-h*h*k*.25f;}
static inline float cone(V p,V a,V b,float r1,float r2){V ba=sub(b,a),pa=sub(p,a);float h=cl(dot(pa,ba)/dot(ba,ba),0,1);return len(sub(pa,mul(ba,h)))-mixf(r1,r2,h);}
static inline float ell(V p,V c,V r){V q=sub(p,c);float k0=len(v(q.x/r.x,q.y/r.y,q.z/r.z)),k1=len(v(q.x/(r.x*r.x),q.y/(r.y*r.y),q.z/(r.z*r.z)));return k0*(k0-1)/(k1+1e-6f);}
// pose
typedef struct{V pel,up,fw,nk,hu,hf;V hip[2],knee[2],ank[2],fdir[2],fup[2];V sh[2],elb[2],wri[2],hand[2];}Pose;
static Pose P; static V cam,cR,cU,cF; static float foc,cyo,glowQ,glowG,dim=1,glowA,glowH,glowC,LW[2],matz,matc;static V bl,bh;static int asym;
static inline V tl(V p){V q=sub(p,P.pel);return v(q.x,dot(q,P.up),dot(q,P.fw));}
static float legd(V p,int i){
  V hp=P.hip[i],kn=P.knee[i],an=P.ank[i],fd=P.fdir[i];
  V th=nrm(sub(kn,hp)),sk=nrm(sub(an,kn));V pq=sub(kn,mul(add(hp,an),.5f));V pf=nrm(sub(pq,mul(th,dot(pq,th)))),pb=mul(nrm(sub(pq,mul(sk,dot(pq,sk)))),-1);
  float l=cone(p,hp,kn,.094f,.057f);
  l=smin(l,cone(p,add(add(hp,mul(th,.14f)),mul(pf,.026f)),add(add(hp,mul(th,.33f)),mul(pf,.014f)),.066f,.050f),.04f);
  l=smin(l,cone(p,kn,an,.052f,.038f),.04f);
  l=smin(l,cone(p,add(add(kn,mul(sk,.08f)),mul(pb,.022f)),add(add(kn,mul(sk,.20f)),mul(pb,.012f)),.044f,.036f),.04f);
  V f=P.fdir[i],fu=P.fup[i],sd=cross(fu,f),r=sub(p,an);float u=dot(r,f)+.035f,w=dot(r,sd),y0=dot(r,fu)+.085f;float L=.19f,t=cl(u/L,0,1);
  float yy=y0-mixf(.046f,.032f,t);float rx=mixf(.038f,.046f,ss(0,.7f,t)),ry=mixf(.044f,.030f,t);
  float du=u-cl(u,0,L);float kk=sqrtf(du*du/(rx*rx)+w*w/(rx*rx)+yy*yy/(ry*ry));float fo=(kk-1)*fminf(rx,ry)*.85f;
  return smin(l,fmaxf(fo,.004f-y0),.018f);
}
static float map(V p){
  V q=tl(p);float ax=sqrtf(q.x*q.x+.0005f);V m=v(ax,q.y,q.z);
  float bt=len(sub(q,v(0,.33f,0)))-.52f,d;
  if(bt>.45f)d=bt;else{
   d=ell(m,v(0,.345f,-.005f),v(.172f,.165f,.108f));
   d=smin(d,ell(m,v(0,.15f,.0f),v(.128f,.17f,.095f)),.07f);
   d=smin(d,ell(m,v(0,.0f,-.005f),v(.152f,.115f,.112f)),.07f);
   d=smin(d,ell(m,v(.070f,-.035f,-.045f),v(.086f,.098f,.078f)),.06f);
   d=smin(d,ell(m,v(.070f,.37f,.055f),v(.090f,.070f,.044f)),.09f);
   d=smin(d,cone(m,v(.03f,.505f,-.012f),v(.165f,.45f,-.005f),.045f,.05f),.05f);
   V z=sub(p,P.nk);V g=v(z.x,dot(z,P.hu),dot(z,P.hf));
   d=smin(d,cone(g,v(0,-.02f,-.012f),v(0,.13f,.006f),.058f,.050f),.05f);
   float h=ell(g,v(0,.255f,.020f),v(.081f,.106f,.097f));h=smin(h,ell(g,v(0,.196f,.040f),v(.054f,.055f,.062f)),.06f);
   d=smin(d,h,.025f);
  }
  int i=p.x>0;
  // bracos
  float a=cone(p,P.sh[i],P.elb[i],.056f,.040f);
  a=smin(a,cone(p,P.elb[i],P.wri[i],.043f,.027f),.02f);
  a=smin(a,cone(p,P.wri[i],P.hand[i],.027f,.025f),.03f);
  d=smin(d,a,.035f);
  {float l=legd(p,i);if(asym&&fabsf(p.x)<.30f)l=smin(l,legd(p,!i),.03f);d=smin(d,l,.05f);}
  return d;
}
static V nor(V p){float e=.0012f;V k1=v(1,-1,-1),k2=v(-1,-1,1),k3=v(-1,1,-1),k4=v(1,1,1);
 return nrm(add(add(mul(k1,map(add(p,mul(k1,e)))),mul(k2,map(add(p,mul(k2,e))))),add(mul(k3,map(add(p,mul(k3,e)))),mul(k4,map(add(p,mul(k4,e)))))));}
static float shadow(V o,V d,float k){float r=1,t=.02f;for(int i=0;i<40&&t<1.9f;i++){float h=map(add(o,mul(d,t)));if(h<.0008f)return 0;r=fminf(r,k*h/t);t+=cl(h,.015f,.15f);}return cl(r,0,1);}
static V bg(float sy){float t=cl(sy/H,0,1);V a=v(.010f,.060f,.045f),b=v(.022f,.135f,.100f),c=v(.008f,.045f,.034f);return t<.55f?mixv(a,b,ss(0,.55f,t)):mixv(b,c,ss(.55f,1,t));}
static V shadeBody(V p,V rd){
  V n=nor(p);V q=tl(p);int i=p.x>0,ia=i;if(asym&&fabsf(p.x)<.3f)i=legd(p,1)<legd(p,0);V hp=P.hip[i],kn=P.knee[i],an=P.ank[i],fd=P.fdir[i];
  V th=sub(kn,hp);float tt=dot(sub(p,hp),th)/dot(th,th);V tn=nrm(th);V pr=sub(sub(p,hp),mul(th,tt));V pq=sub(kn,mul(add(hp,an),.5f));V pf=nrm(sub(pq,mul(tn,dot(pq,tn))));
  float dth=len(pr);
  // cores
  V skin=v(.66f,.70f,.67f),col=skin;
  float onthigh=(dth<.125f)?1:0;
  float edge=.006f;
  float arm=fminf(cone(p,P.sh[ia],P.elb[ia],.060f,.046f),cone(p,P.elb[ia],P.hand[ia],.048f,.032f));
  V m=v(fabsf(q.x),q.y,q.z);
  float tor=fminf(fminf(ell(m,v(0,.345f,-.005f),v(.180f,.17f,.125f)),ell(m,v(0,.15f,0),v(.130f,.17f,.098f))),ell(m,v(0,0,-.01f),v(.155f,.12f,.118f)));
  float leg=fminf(cone(p,hp,kn,.096f,.060f),cone(p,kn,an,.056f,.042f));
  int isArm=arm<tor&&arm<leg,isLeg=!isArm&&leg<tor-.004f;
  float shorts=0,shirt=0;
  float ab=dot(sub(p,P.sh[ia]),nrm(sub(P.elb[ia],P.sh[ia])));
  if(isArm)shirt=1-ss(.118f,.126f,ab);
  else if(isLeg){float below=dot(sub(p,kn),nrm(sub(an,kn)));shorts=((below>.03f&&tt>.8f)||cone(p,kn,an,.056f,.042f)<cone(p,hp,kn,.096f,.060f)-.002f)?0:1-ss(.435f,.45f,tt);}
  else{V z=sub(p,P.nk);float nk=len(v(z.x*.85f,dot(z,P.up)-.055f,dot(z,P.fw)-.02f))-.098f;float hy=dot(z,P.hu);
    shirt=ss(-edge,edge,nk)*ss(.075f,.087f,q.y);if(hy>.075f)shirt=0;shorts=1-ss(.075f,.087f,q.y);}
  col=mixv(col,v(.028f,.20f,.145f),shirt);
  col=mixv(col,v(.030f,.045f,.045f),shorts);
  float shoe=0;V ra=sub(p,an);float yl=dot(ra,P.fup[i])+.085f;if(isLeg||len(ra)<.12f){if(len(ra)<.26f){float top=.088f-.10f*fmaxf(dot(ra,fd)-.02f,0);shoe=1-ss(top-.004f,top+.004f,yl);}}
  if(isArm&&len(ra)>.2f)shoe=0;
  col=mixv(col,v(.10f,.50f,.36f),shoe); if(shoe>.5f&&yl<.022f)col=v(.80f,.84f,.80f);
  // musculos
  float mq=0,mg=0,ma=0,mh=0,mc=0;V sk=nrm(sub(an,kn));float tk=dot(sub(p,kn),sk)/.43f;
  if(onthigh&&!isArm){float fr=dot(nrm(pr),pf);float inn=dot(nrm(pr),v(i?-1:1,0,0));ma=ss(.10f,.26f,tt)*(1-ss(.72f,.92f,tt))*ss(.25f,.7f,inn)*LW[i];mh=ss(.12f,.30f,tt)*(1-ss(.80f,.98f,tt))*ss(.0f,.45f,-fr)*LW[i];mq=LW[i]*ss(.14f,.30f,tt)*(1-ss(.88f,1.0f,tt))*ss(-.10f,.35f,fr);}
  if(isLeg&&tk>0&&tk<.8f&&shoe<.5f){V pk=sub(sub(p,kn),mul(sk,tk*.43f));V bk=sub(sk,sk);V pq2=sub(kn,mul(add(hp,an),.5f));bk=mul(nrm(sub(pq2,mul(sk,dot(pq2,sk)))),-1);mc=ss(.06f,.18f,tk)*(1-ss(.48f,.66f,tk))*ss(-.15f,.4f,dot(nrm(pk),bk));}
  {V g=v(fabsf(q.x)-.078f,q.y+.035f,q.z+.085f);mg=(isArm?0:1)*(1-ss(.04f,.115f,len(v(g.x,g.y*.85f,g.z))));mg*=ss(.0f,.4f,-dot(n,P.fw)+.35f);}
  float gq=fmaxf(fmaxf(mq*glowQ,ma*glowA),fmaxf(mh*glowH,mc*glowC)),gg=mg*glowG,gl=fmaxf(gq,gg);
  float stri=.86f+.14f*sinf(dot(cross(tn,pf),pr)*330.f);
  V hot=v(1.0f,.22f,.03f);col=mixv(col,mul(hot,gq>gg?stri:1),gl*.88f);
  // luz
  V L1=nrm(v(cR.x*-.55f+cU.x*.75f-cF.x*.65f,.80f,cR.z*-.55f-cF.z*.65f));
  V L2=nrm(v(cR.x*.9f+cF.x*.55f,.35f,cR.z*.9f+cF.z*.55f));V L3=nrm(v(-cR.x*.9f+cF.x*.7f,.25f,-cR.z*.9f+cF.z*.7f));
  float d1=fmaxf(dot(n,L1),0);if(d1>0)d1*=.25f+.75f*shadow(add(p,mul(n,.008f)),L1,9);
  float ao=1;{float o=0,sc=1;for(int k=1;k<=4;k++){float h=.018f*k*k*.6f+.01f;o+=(h-map(add(p,mul(n,h))))*sc;sc*=.72f;}ao=cl(1-2.6f*o,0.15f,1);}
  float am=.5f+.5f*n.y;float fr=powf(1-cl(-dot(n,rd),0,1),3);
  V li=add(mul(v(1.0f,.97f,.92f),1.25f*d1),mul(mixv(v(.06f,.12f,.10f),v(.26f,.36f,.33f),am),ao));
  li=add(li,mul(v(.30f,.85f,.62f),.85f*fmaxf(dot(n,L2),0)*(.35f+.65f*fr)*ao));li=add(li,mul(v(.35f,.6f,.55f),.35f*fmaxf(dot(n,L3),0)*ao));
  V c=v(col.x*li.x,col.y*li.y,col.z*li.z);
  V hv=nrm(sub(L1,rd));float sp=powf(fmaxf(dot(n,hv),0),34)*.16f*d1;c=add(c,v(sp,sp,sp));
  c=add(c,mul(v(.20f,.70f,.50f),fr*.30f*ao));
  c=add(c,mul(hot,gl*(.22f+.30f*fr)));
  return c;
}
static int hitb(V o,V d,float m){float lo[3]={bl.x-m,0,bl.z-m},hi[3]={bh.x+m,bh.y+m,bh.z+m},a0=0,b0=9,oo[3]={o.x,o.y,o.z},dd[3]={d.x,d.y,d.z};for(int k=0;k<3;k++){float a=(lo[k]-oo[k])/dd[k],b=(hi[k]-oo[k])/dd[k];if(a>b){float z=a;a=b;b=z;}a0=fmaxf(a0,a);b0=fminf(b0,b);}return a0<b0;}
static V trace(float px,float py){
  V rd=nrm(add(cF,add(mul(cR,(px-W*.5f)/foc),mul(cU,(cyo-py)/foc))));
  V back=bg(py);
  // caixa do corpo
  float tn=0,tf=20;{float lo[3]={bl.x,fmaxf(bl.y,0),bl.z},hi[3]={bh.x,bh.y,bh.z},o[3]={cam.x,cam.y,cam.z},d[3]={rd.x,rd.y,rd.z};for(int k=0;k<3;k++){float a=(lo[k]-o[k])/d[k],b=(hi[k]-o[k])/d[k];if(a>b){float z=a;a=b;b=z;}if(a>tn)tn=a;if(b<tf)tf=b;}}
  if(tn<tf){float t=tn;for(int i=0;i<90&&t<tf;i++){float h=map(add(cam,mul(rd,t)));if(h<.0006f){return shadeBody(add(cam,mul(rd,t)),rd);}t+=h*.95f;}}
  if(rd.y<-.001f){float t=-cam.y/rd.y;V p=add(cam,mul(rd,t));float R=sqrtf(p.x*p.x+p.z*p.z);
    V fl=v(.026f,.120f,.092f);float mx=fabsf(p.x)-(matz<.6f?.60f:.50f),mz=fabsf(p.z-matc)-matz;float md=len(v(fmaxf(mx,0),0,fmaxf(mz,0)))+fminf(fmaxf(mx,mz),0)-.05f;
    float mat=1-ss(-.004f,.004f,md);fl=mixv(fl,v(.050f,.245f,.180f),mat);float ln=1-ss(.004f,.008f,fabsf(md+.045f));fl=mixv(fl,v(.10f,.42f,.31f),ln*.7f);
    float sh=1,ao=1;if(R<1.7f){V L=nrm(v(cR.x*-.55f-cF.x*.65f,.95f,cR.z*-.55f-cF.z*.65f));sh=1;if(hitb(p,L,.12f))sh=.35f+.65f*shadow(add(p,v(0,.004f,0)),L,7);float h=1;if(p.x>bl.x-.1f&&p.x<bh.x+.1f&&p.z>bl.z-.1f&&p.z<bh.z+.1f)h=map(add(p,v(0,.05f,0)));ao=mixf(.45f,1,ss(-.02f,.14f,h));sh=mixf(sh,1,ss(1.2f,1.7f,R));}
    float li=(.45f+.75f*expf(-R*R*.55f));fl=mul(fl,li*sh*ao*1.25f);
    float fade=ss(1.0f,3.4f,R);return mixv(fl,back,fade);}
  return back;
}
static unsigned char out[W*H*3];static V buf[W*H];static volatile int row;static int pass;
static inline float tm(float x){x=fmaxf(x*dim,0);x=x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f);return powf(cl(x,0,1),1/2.2f);}
static V tmv(V c){return v(tm(c.x*.62f),tm(c.y*.62f),tm(c.z*.62f));}
static float lum(V c){return c.x*.3f+c.y*.6f+c.z*.1f;}
static unsigned char *edge;
static void*work(void*a){(void)a;int y;while((y=__sync_fetch_and_add(&row,4))<H)for(int yy=y;yy<y+4&&yy<H;yy++)for(int x=0;x<W;x++){int i=yy*W+x;
  if(pass==0)buf[i]=tmv(trace(x+.5f,yy+.5f));
  else if(edge[i]){V c=v(0,0,0);static const float o[4][2]={{.125f,.375f},{.625f,.125f},{.875f,.625f},{.375f,.875f}};for(int k=0;k<4;k++)c=add(c,tmv(trace(x+o[k][0],yy+o[k][1])));c=mul(c,.25f);out[i*3]=c.x*255+.5f;out[i*3+1]=c.y*255+.5f;out[i*3+2]=c.z*255+.5f;}
  else{V c=buf[i];float dn=((x*73+yy*151)%16)/16.f;out[i*3]=c.x*255+dn;out[i*3+1]=fminf(c.y*255+dn,255);out[i*3+2]=c.z*255+dn;}}return 0;}
static void run(){row=0;pthread_t t[2];for(int i=0;i<2;i++)pthread_create(t+i,0,work,0);for(int i=0;i<2;i++)pthread_join(t[i],0);}
static V rv(void){V a;if(scanf("%f %f %f",&a.x,&a.y,&a.z)!=3)exit(0);return a;}
int main(){edge=malloc(W*H);float az,ds,cy,ty,tz;foc=1900;cyo=610;
  while(scanf("%f %f %f %f %f %f %f %f %f %f %f %f %f %f",&az,&ds,&cy,&ty,&tz,&matz,&matc,&glowQ,&glowA,&glowH,&glowC,&glowG,&LW[0],&LW[1])==14){
    P.pel=rv();P.up=rv();P.nk=rv();P.hu=rv();P.fw=v(0,-P.up.z,P.up.y);P.hf=v(0,-P.hu.z,P.hu.y);
    V*a[]={P.hip,P.knee,P.ank,P.fdir,P.sh,P.elb,P.wri,P.hand};for(int k=0;k<8;k++)for(int i=0;i<2;i++)a[k][i]=rv();
    for(int i=0;i<2;i++){V f=P.fdir[i];P.fup[i]=nrm(sub(v(0,1,0),mul(f,f.y)));}
    asym=fabsf(P.knee[0].y-P.knee[1].y)+fabsf(P.knee[0].z-P.knee[1].z)>.01f;
    V pt[24];int n=0;pt[n++]=P.pel;pt[n++]=add(P.nk,mul(P.hu,.27f));pt[n++]=P.nk;for(int k=0;k<8;k++)if(k!=3)for(int i=0;i<2;i++)pt[n++]=a[k][i];for(int i=0;i<2;i++)pt[n++]=add(P.ank[i],mul(P.fdir[i],.16f));
    bl=bh=pt[0];for(int i=1;i<n;i++){bl=v(fminf(bl.x,pt[i].x),fminf(bl.y,pt[i].y),fminf(bl.z,pt[i].z));bh=v(fmaxf(bh.x,pt[i].x),fmaxf(bh.y,pt[i].y),fmaxf(bh.z,pt[i].z));}
    bl=sub(bl,v(.10f,.14f,.15f));bh=add(bh,v(.10f,.13f,.15f));
    V tg=v(0,ty,tz);cam=v(sinf(az)*ds,cy,tz+cosf(az)*ds);cF=nrm(sub(tg,cam));cR=nrm(cross(cF,v(0,1,0)));cU=cross(cR,cF);
    pass=0;run();
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){int i=y*W+x;float l=lum(buf[i]),e=0;if(x)e=fmaxf(e,fabsf(l-lum(buf[i-1])));if(x<W-1)e=fmaxf(e,fabsf(l-lum(buf[i+1])));if(y)e=fmaxf(e,fabsf(l-lum(buf[i-W])));if(y<H-1)e=fmaxf(e,fabsf(l-lum(buf[i+W])));edge[i]=e>.045f;}
    pass=1;run();fwrite(out,1,sizeof out,stdout);fflush(stdout);}
}
