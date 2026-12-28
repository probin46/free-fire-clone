package com.freefireclone;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.*;
import android.view.*;
import java.util.*;

public class MainActivity extends Activity {
 @Override public void onCreate(Bundle b){super.onCreate(b);getWindow().getDecorView().setSystemUiVisibility(5894|1024|512|4096);setContentView(new GameView());}
 class GameView extends View {
  Paint p=new Paint(3); Random rng=new Random(); ArrayList<Bot> bots=new ArrayList<>(); float px,py,vx,vy; int hp=100,kills=0; long last=0; boolean ended=false,won=false; float joyX,joyY,fireX,fireY; boolean moving=false,firing=false; float scale=1;
  class Bot {float x,y;int hp=40;long shot;Bot(float a,float b){x=a;y=b;}}
  GameView(){super(MainActivity.this);setLayerType(View.LAYER_TYPE_SOFTWARE,null);reset();}
  void reset(){bots.clear();hp=100;kills=0;ended=false;won=false;px=700;py=450;for(int i=0;i<7;i++)bots.add(new Bot(180+rng.nextInt(1000),120+rng.nextInt(550)));}
  void paint(Canvas c,int color){p.setColor(color);p.setStyle(Paint.Style.FILL);}
  void text(Canvas c,String s,float x,float y,int size,int color){paint(c,color);p.setTextSize(size);p.setTypeface(Typeface.create("sans-serif",Typeface.BOLD));c.drawText(s,x,y,p);}
  @Override protected void onDraw(Canvas c){super.onDraw(c);float w=getWidth(),h=getHeight();c.drawColor(Color.rgb(45,75,48));p.setColor(0x22333333);for(int x=0;x<w;x+=70)for(int y=0;y<h;y+=70)c.drawCircle(x+((y/70)%2)*30,y,2,p);
   // arena cover
   for(int i=0;i<12;i++){float x=90+(i%4)*290,y=100+(i/4)*210;paint(c,0xff6e5941);c.drawRoundRect(x,y,x+65,y+45,7,7,p);paint(c,0xff897253);c.drawRect(x+5,y+5,x+60,y+10,p);}
   if(!ended){long now=System.currentTimeMillis();float dt=last==0?.016f:Math.min(.04f,(now-last)/1000f);last=now;px=Math.max(35,Math.min(w-35,px+vx*dt));py=Math.max(35,Math.min(h-35,py+vy*dt));
    for(Iterator<Bot> it=bots.iterator();it.hasNext();){Bot b=it.next();float dx=px-b.x,dy=py-b.y,d=(float)Math.hypot(dx,dy);if(d>1){b.x+=dx/d*38*dt;b.y+=dy/d*38*dt;}if(d<230&&now-b.shot>1100){b.shot=now;if(d<260)hp-=4;}if(b.hp<=0){it.remove();kills++;}}
    if(firing&&!bots.isEmpty()){Bot target=null;float best=Float.MAX_VALUE;for(Bot b:bots){float d=(float)Math.hypot(px-b.x,py-b.y);if(d<best){best=d;target=b;}}if(target!=null&&best<430)target.hp-=2;}
    if(hp<=0){ended=true;won=false;}if(bots.isEmpty()){ended=true;won=true;}
   }
   // bots and player
   for(Bot b:bots){paint(c,0xffd34c42);c.drawCircle(b.x,b.y,19,p);paint(c,0xff222222);c.drawRect(b.x-20,b.y-29,b.x+20,b.y-24,p);paint(c,0xff52d66b);c.drawRect(b.x-20,b.y-29,b.x-20+40*(b.hp/40f),b.y-24,p);}
   paint(c,0xff42b7e8);c.drawCircle(px,py,22,p);paint(c,Color.WHITE);c.drawCircle(px,py,7,p);paint(c,0xff263238);c.drawCircle(px,py-27,5,p);
   paint(c,0xaa101820);c.drawRoundRect(18,16,270,72,14,14,p);text(c,"HP  "+Math.max(0,hp)+"     ELIMS  "+kills,34,52,21,Color.WHITE);text(c,"OFFLINE SURVIVAL  •  BOTS LEFT: "+bots.size(),w-365,42,17,Color.WHITE);
   // joystick and fire controls
   paint(c,0x55333333);c.drawCircle(95,h-95,62,p);paint(c,0x889eeee);c.drawCircle(moving?joyX:95,moving?joyY:h-95,25,p);paint(c,0x66ff5722);c.drawCircle(w-105,h-100,58,p);text(c,"FIRE",w-137,h-92,20,Color.WHITE);
   if(ended){paint(c,0xdd071018);c.drawRect(0,0,w,h,p);text(c,won?"BOOYAH!":"ELIMINATED",w/2-120,h/2-25,38,Color.WHITE);text(c,"Tap anywhere to play again",w/2-130,h/2+25,20,0xffdddddd);}postInvalidateDelayed(16);
  }
  @Override public boolean onTouchEvent(android.view.MotionEvent e){float x=e.getX(),y=e.getY();int a=e.getActionMasked();if(ended){if(a==0){reset();return true;}return true;}if(a==0||a==2){moving=false;firing=false;for(int i=0;i<e.getPointerCount();i++){float tx=e.getX(i),ty=e.getY(i);if(tx<getWidth()*.42&&ty>getHeight()*.48){moving=true;joyX=tx;joyY=ty;float dx=tx-95,dy=ty-(getHeight()-95),d=(float)Math.hypot(dx,dy);if(d>12){vx=dx/d*190;vy=dy/d*190;}else{vx=0;vy=0;}}else if(tx>getWidth()*.65&&ty>getHeight()*.45){firing=true;}}if(!moving){vx=0;vy=0;}invalidate();return true;}if(a==1||a==3){moving=false;firing=false;vx=vy=0;return true;}return true;}
 }
}
