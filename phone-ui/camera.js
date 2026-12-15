(function () {
  "use strict";
  function create(svg, shell, onChange=()=>{}) {
    const c={zoom:1,x:0,y:0},pointers=new Map();let start=null,moved=false,until=0;
    function box(){const b=shell.getBoundingClientRect();return {left:b.left||0,top:b.top||0,width:b.width||920,height:b.height||500};}
    function size(){const b=box();return {w:Math.max(440,500*b.width/b.height)/c.zoom,h:500/c.zoom};}
    function draw(){const s=size();svg.setAttribute("viewBox",`${c.x-s.w/2} ${c.y-s.h/2} ${s.w} ${s.h}`);onChange(c.zoom);}
    function zoom(factor,x,y){const b=box(),old=size(),n=Math.max(1,Math.min(3,c.zoom*factor));
      const nx=x===undefined?0:(x-b.left)/b.width-.5,ny=y===undefined?0:(y-b.top)/b.height-.5;
      c.zoom=n;const s=size();c.x+=nx*(old.w-s.w);c.y+=ny*(old.h-s.h);draw();}
    function begin(){const ps=[...pointers.values()];const b=box();
      if(ps.length===1)start={x:ps[0].x,y:ps[0].y,cx:c.x,cy:c.y,w:size().w,h:size().h,b};
      else if(ps.length>=2)start={pinch:true,d:Math.max(1,Math.hypot(ps[0].x-ps[1].x,ps[0].y-ps[1].y)),z:c.zoom,mx:(ps[0].x+ps[1].x)/2,my:(ps[0].y+ps[1].y)/2};}
    svg.addEventListener("pointerdown",e=>{if(e.button!==undefined&&e.button!==0)return;
      pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});if(pointers.size===1)moved=false;else moved=true;begin();
});
    svg.addEventListener("pointermove",e=>{if(!pointers.has(e.pointerId)||!start)return;
      pointers.set(e.pointerId,{x:e.clientX,y:e.clientY});const ps=[...pointers.values()];
      if(ps.length>=2&&start.pinch){const d=Math.hypot(ps[0].x-ps[1].x,ps[0].y-ps[1].y);zoom(start.z*d/start.d/c.zoom,(ps[0].x+ps[1].x)/2,(ps[0].y+ps[1].y)/2);moved=true;}
      else if(!start.pinch){const dx=e.clientX-start.x,dy=e.clientY-start.y;
        if(Math.hypot(dx,dy)>6)moved=true;
        if(moved){c.x=start.cx-dx*start.w/start.b.width;c.y=start.cy-dy*start.h/start.b.height;draw();}}
      if(moved){if(svg.setPointerCapture)svg.setPointerCapture(e.pointerId);e.preventDefault();}});
    function end(e){if(!pointers.has(e.pointerId))return;pointers.delete(e.pointerId);if(moved)until=Date.now()+350;begin();}
    svg.addEventListener("pointerup",end);svg.addEventListener("pointercancel",end);
    svg.addEventListener("wheel",e=>{e.preventDefault();zoom(e.deltaY<0?1.12:1/1.12,e.clientX,e.clientY);},{passive:false});
    return {draw,zoom,overview(){Object.assign(c,{zoom:1,x:0,y:0});draw();},suppressed:()=>Date.now()<until,state:()=>({...c})};
  }
  window.rpgCamera={create};
}());
