/* Browser regression: a hidden fallback may not push a loaded portrait out of its turn button.
   Run against the actual UI after its images finish loading. This does not mutate game state. */
(function(root){
 "use strict";
 function rect(element){const r=element.getBoundingClientRect();return {x:r.x,y:r.y,w:r.width,h:r.height};}
 function fits(inner,outer){return inner.x>=outer.x-.5&&inner.y>=outer.y-.5&&inner.x+inner.w<=outer.x+outer.w+.5&&inner.y+inner.h<=outer.y+outer.h+.5;}
 root.checkTurnPortraits=function(){
  const buttons=Array.from(document.querySelectorAll("#turn-order>button"));if(!buttons.length)throw Error("No turn buttons to check.");
  return buttons.map(button=>{
   const image=button.querySelector("img"),token=button.querySelector(".small-token"),box=rect(button),actor=button.dataset.actor;
   if(image&&!image.hidden&&image.complete&&image.naturalWidth>0){
    if(token&&(!token.hidden||getComputedStyle(token).display!=="none"||rect(token).w!==0))throw Error("Fallback occupies loaded portrait space for actor "+actor);
    if(!fits(rect(image),box))throw Error("Loaded portrait clipped for actor "+actor);
    return {actor,mode:"portrait",box,image:rect(image)};
   }
   if(!token||token.hidden||getComputedStyle(token).display==="none"||!fits(rect(token),box))throw Error("Missing or clipped fallback for actor "+actor);
   if(image&&getComputedStyle(image).display!=="none")throw Error("Failed portrait still occupies space for actor "+actor);
   return {actor,mode:"fallback",box,token:rect(token)};
  });
 };
})(window);
