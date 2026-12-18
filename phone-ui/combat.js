(function () {
  "use strict";
  const api=window.rpgBoard;
  const phases = new Set(["setup","playing","won","lost"]), blocks = new Set(["none","sensors","moving","restore","remove"]);
  const presences = new Set(["unbound","present","missing","uncertain","duplicate"]);
  const actions = new Set(["none","start","move","turn","attack","end-turn","stop"]);
  const integer = (v,min,max) => Number.isInteger(v) && v >= min && v <= max;
  const tile = v => v === null || integer(v,1,37), face = v => v === null || integer(v,0,5);
  const uint = v => integer(v,0,4294967295), text = v => typeof v === "string" && v.length > 0;
  let state = null, online = false, busy = false;
  function name(id) {
    if (!id) return "geen";
    const enemy = state && state.combat.enemies.find(e => e.id === id);
    return enemy ? enemy.label : window.rpgUi.heroName(id);
  }
  function invalid() {throw Error("Onverwachte combatgegevens.");}
  function validate(next) {
    try {window.rpgSession.validateSession(next && next.session);} catch (error) {invalid();}
    const c = next && next.combat, s = next && next.session;
    const dungeon=c?.dungeon,sandbox=next?.sandbox?.active?next.sandbox:null;
    if(next?.sandbox){const b=next.sandbox;if(b.version!==1||typeof b.active!=="boolean"||!["inactive","place","paused","playing","lost"].includes(b.stage)||["certain","ambiguous","canPause","canEdit"].some(k=>typeof b[k]!=="boolean")||!integer(b.heroes,0,4)||!integer(b.count,0,11)||!integer(b.bound,0,b.count)||b.active&&(b.heroes<1||b.count<1||b.heroes+b.count>12)||!Array.isArray(b.dummies)||b.dummies.length!==b.count||!Array.isArray(b.monsters)||!b.monsters.length||b.monsters.length>64)invalid();const catalogue=new Set();for(const m of b.monsters){if(!integer(m.id,1,255)||catalogue.has(m.id)||!text(m.type)||!text(m.name)||!Array.isArray(m.stats)||m.stats.length!==4||m.stats.some(v=>!uint(v.hp)||!v.hp||!uint(v.damage)||!v.damage||!uint(v.armor)||!uint(v.ward)))invalid();catalogue.add(m.id);}const feet=new Set();for(const d of b.dummies){if(!integer(d.actor,b.heroes+1,12)||!catalogue.has(d.monster)||!text(d.name)||d.pattern!==null&&(!integer(d.pattern,1,12)||feet.has(d.pattern))||typeof d.active!=="boolean")invalid();if(d.pattern!==null)feet.add(d.pattern);}if(b.expected&&(!text(b.expected.name)||b.expected.pattern!==null&&!integer(b.expected.pattern,1,12)))invalid();}

    if(dungeon){const d=dungeon,mask=a=>Array.isArray(a)&&a.length<=37&&new Set(a).size===a.length&&a.every(t=>integer(t,1,37));
      if(![1,2,3,4,5].includes(d.version)||!["clear","place","explore","combat","complete","defeat"].includes(d.stage)||!integer(d.room,1,2)||d.rooms!==2||!text(d.name)||!integer(d.viewActor,1,4)||!integer(d.heroes,1,4)||d.viewActor>d.heroes||!integer(d.queued,0,3)||["certain","busy","exploring","canLeave","canInvestigate","cartClaimed"].some(k=>typeof d[k]!=="boolean")||(d.errors!==undefined&&!mask(d.errors))||!mask(d.floor)||!mask(d.obstacles)||!mask(d.gather)||!integer(d.exit,1,37)||[...d.obstacles,...d.gather,d.exit].some(t=>!d.floor.includes(t))||d.canLeave&&(!d.exploring||!d.certain||d.queued)||!Array.isArray(d.charges)||d.charges.length>5||d.charges.some(q=>!integer(q.actor,1,c.capacity)||!mask(q.tiles)))invalid();
      if(d.version>=2){const q=d.interaction;if(q!==null&&(!q||!integer(q.id,1,4294967295)||!(d.version>=5?["door","cart","table-a","table-b","notice"]:["door","cart","table-a","table-b","ring","hook","winch","notice"]).includes(q.kind)||!integer(q.actor,1,d.heroes)||typeof q.canRespond!=="boolean"))invalid();}
      if(d.version>=3){const n=d.narration;if(!integer(d.food,0,10)||d.foodGoal!==10||n!==null&&(!n||!integer(n.id,1,4294967295)||!integer(n.cue,1,4)||!integer(n.duration,1,120000)||!integer(n.elapsed,0,n.duration)||!text(n.text)||n.text.length>2000||!d.busy))invalid();}
      if(d.version>=4){if(!uint(d.foodSequence)||!integer(d.lastFood,0,3)||!integer(d.tableFood,0,3)||!integer(d.lostFood,0,3)||typeof d.rope!=="boolean"||d.version===4&&(!integer(d.puzzleStep,0,3)||typeof d.puzzleSolved!=="boolean")||!Array.isArray(d.foodDrops)||d.foodDrops.some(v=>!integer(v.tile,1,37)||!integer(v.count,1,3))||!Array.isArray(d.couriers)||d.couriers.some(v=>!integer(v.actor,1,c.capacity)||!integer(v.food,0,3)||typeof v.escaped!=="boolean"))invalid();const q=d.interaction;if(q&&(!text(q.title)&&!["door","cart"].includes(q.kind)||typeof q.text!=="string"||typeof q.single!=="boolean"||q.single!==(q.kind==="notice")))invalid();}
      const e=d.expected;if(e&&(!integer(e.actor,1,c.capacity)||!text(e.name)||!integer(e.pattern,1,12)||!integer(e.tile,1,37)||!face(e.facing)||typeof e.hero!=="boolean"||typeof e.arrival!=="boolean"))invalid();
    }
    if (!c || !integer(c.capacity,1,37) || !integer(c.revision,1,4294967295) || !phases.has(c.phase) || !uint(c.round) ||
        !integer(c.partySize,0,4) || !integer(c.active,0,c.capacity) || !integer(c.ap,0,2) ||
        typeof c.attacked !== "boolean" || !blocks.has(c.block) || !integer(c.blockedActor,0,c.capacity) ||
        !integer(c.target,0,c.capacity) || !integer(c.bindingEnemy,0,c.capacity) || !Array.isArray(c.enemies) ||
        c.enemies.length > c.capacity - s.heroCount || !Array.isArray(c.units) || !Array.isArray(c.order) ||
        !Array.isArray(c.attacks) || !Array.isArray(c.moves) || c.moves.length !== 37 ||
        c.moves.some(v => !integer(v,0,2)) || !c.last || !actions.has(c.last.kind)) invalid();
    const enemyIds = new Set(), bound = new Set(s.heroes.map(h => h.patternId).filter(p => p !== null));
    for (const e of c.enemies) {
      if (!e || !integer(e.id,s.heroCount+1,c.capacity) || enemyIds.has(e.id) || !text(e.label) || !text(e.type) || !text(e.name) ||
          !presences.has(e.presence) || !(e.patternId === null || integer(e.patternId,1,12)) || !tile(e.tile) || !face(e.facing) ||
          !uint(e.hp) || !uint(e.maxHp) || e.hp > e.maxHp || !uint(e.damage) || !integer(e.target,0,s.heroCount) ||
          (e.presence === "present" && (e.patternId === null || e.tile === null || e.facing === null)) ||
          (e.patternId !== null && bound.has(e.patternId))) invalid();
      if(e.portrait!==undefined&&e.portrait!==null&&(typeof e.portrait!=="string"||!/^[a-z0-9-]+\.webp$/.test(e.portrait)))invalid();
      enemyIds.add(e.id);if (e.patternId !== null) bound.add(e.patternId);
    }
    if (c.bindingEnemy && (c.phase !== "setup" || !enemyIds.has(c.bindingEnemy))) invalid();
    const ids = new Set(), patterns = new Set();
    for (const u of c.units) {
      if (!u || !integer(u.id,1,c.capacity) || ids.has(u.id) || !integer(u.patternId,1,12) || patterns.has(u.patternId) ||
          !["hero","enemy"].includes(u.kind) || (u.kind === "enemy") !== enemyIds.has(u.id) ||
          !integer(u.controller,u.kind === "enemy" ? 0 : 1,u.kind === "enemy" ? 0 : 4) ||
          !uint(u.hp) || !integer(u.maxHp,1,4294967295) || u.hp > u.maxHp || !integer(u.damage,u.kind==="hero"&&c.brakk?.progression?0:1,4294967295) ||
          !integer(u.initiative,-32768,32767) || !integer(u.roll,-32767,32773) || !integer(u.tile,1,37) ||
          !integer(u.facing,0,5) || !integer(u.target,0,s.heroCount) || !Array.isArray(u.threats)) invalid();
      ids.add(u.id);patterns.add(u.patternId);
      if(u.submerged!==undefined&&(typeof u.submerged!=="boolean"||u.submerged&&(!u.hp||u.kind!=="enemy"||c.enemies.find(e=>e.id===u.id)?.type!=="hive-burrower")))invalid();
      if (u.kind === "hero") {
        const h = s.heroes.find(h => h.id === u.id), seen = new Set();
        if (!h || h.controller !== u.controller || h.patternId !== u.patternId || u.target || u.threats.length !== c.enemies.length) invalid();
        for (const t of u.threats) {
          if (!t || !enemyIds.has(t.enemy) || seen.has(t.enemy) || !uint(t.value)) invalid();seen.add(t.enemy);
        }
      } else {
        const e = c.enemies.find(e => e.id === u.id);
        if (u.threats.length || e.patternId !== u.patternId || e.hp !== u.hp || e.maxHp !== u.maxHp || e.damage !== u.damage || e.target !== u.target) invalid();
      }
    }
    if (c.order.length !== c.units.length || new Set(c.order).size !== c.order.length || c.order.some(id => !ids.has(id)) ||
        (c.active && !ids.has(c.active)) || (c.blockedActor && !ids.has(c.blockedActor)) ||
        (c.phase === "setup" ? c.units.length !== 0 || c.active !== 0 :
          c.partySize !== s.heroCount || c.units.length !== s.heroCount + c.enemies.length || !c.enemies.length) ||
        (c.phase === "playing" && (!c.active || !c.units.find(u => u.id === c.active).hp))) invalid();
    if (c.pending && (c.phase !== "playing" || !enemyIds.has(c.active) || c.pending.actor !== c.active ||
        !["move","turn"].includes(c.pending.kind) || !integer(c.pending.tile,1,37) ||
        !integer(c.pending.facing,0,5) || !integer(c.pending.cost,1,c.ap))) invalid();
    if(c.enemyMotion!==undefined&&c.enemyMotion!==null){const m=c.enemyMotion,u=c.units.find(u=>u.id===m.actor);
      if(c.phase!=="playing"||!enemyIds.has(m.actor)||!["move","turn"].includes(m.kind)||!integer(m.from,1,37)||!integer(m.tile,1,37)||!integer(m.facing,0,5)||typeof m.lifted!=="boolean"||!u||m.from!==u.tile||m.kind==="turn"&&m.tile!==m.from||!["none","moving"].includes(c.block))invalid();
      if(!(c.pending?.actor===m.actor||c.skills?.motion?.actor===m.actor))invalid();
    }
    if (c.attacks.length !== c.enemies.length) invalid();
    const targets = new Set();
    for (const a of c.attacks) {
      if (!a || !enemyIds.has(a.target) || targets.has(a.target) || !uint(a.damage) ||
          (a.damage && (c.phase !== "playing" || !c.active || enemyIds.has(c.active) || c.attacked || !c.ap || c.block !== "none"))) invalid();
      targets.add(a.target);
    }
    if(c.hive!==undefined){
      const h=c.hive,terrain=new Set(dungeon?dungeon.floor.filter(t=>!dungeon.obstacles.includes(t)):next.tiles.map(t=>t.id)),validTiles=v=>Array.isArray(v)&&v.length<=37&&new Set(v).size===v.length&&v.every(t=>integer(t,1,37)&&terrain.has(t));
      if(!h||!Array.isArray(h.warnings)||h.warnings.length>c.capacity||!Array.isArray(h.hazards)||h.hazards.length>c.capacity||!Array.isArray(h.buffs)||h.buffs.length>c.capacity)invalid();
      for(const q of h.warnings)if(!q||!enemyIds.has(q.actor)||!["toxic-pool","tunnel-strike"].includes(q.kind)||!validTiles(q.tiles))invalid();
      for(const q of h.hazards)if(!q||!enemyIds.has(q.owner)||!validTiles(q.tiles)||!q.tiles.length||!uint(q.untilRound)||q.untilRound<=c.round)invalid();
      const buffed=new Set();for(const q of h.buffs){if(!q||!enemyIds.has(q.actor)||!enemyIds.has(q.source)||buffed.has(q.actor)||!integer(q.turns,1,2))invalid();buffed.add(q.actor);}
      if(h.burrowers!==undefined){if(!Array.isArray(h.burrowers)||h.burrowers.length>c.capacity)invalid();const seen=new Set();for(const q of h.burrowers){const u=c.units.find(u=>u.id===q?.actor);if(!u||!enemyIds.has(q.actor)||seen.has(q.actor)||c.enemies.find(e=>e.id===q.actor)?.type!=="hive-burrower"||!["lift","underground","warning","place"].includes(q.stage)||!validTiles(q.trail)||!q.trail.length||!!u.submerged!==(q.stage!=="lift"))invalid();seen.add(q.actor);}for(const u of c.units)if(u.submerged&&!seen.has(u.id))invalid();}
      if(h.motion!==undefined&&h.motion!==null){const m=h.motion,q=h.burrowers?.find(q=>q.actor===m?.actor);if(!q||!["lift","place","remove"].includes(m.kind)||!validTiles([m.tile])||!(m.facing===null||integer(m.facing,0,5))||m.kind==="place"&&q.stage!=="place"||m.kind==="lift"&&q.stage!=="lift"||m.kind!=="remove"&&m.facing===null)invalid();}
      if(h.effect!==null&&(!h.effect||!uint(h.effect.sequence)||!enemyIds.has(h.effect.actor)||!text(h.effect.name)))invalid();
    }
    if(c.damageEvents!==undefined){
      if(!uint(c.damageSequence)||!Array.isArray(c.damageEvents)||c.damageEvents.length>8)invalid();
      let previous=0;
      for(const hit of c.damageEvents){if(!hit||!integer(hit.id,1,c.damageSequence)||hit.id<=previous||!ids.has(hit.actor)||!ids.has(hit.target)||!integer(hit.amount,1,4294967295)||!integer(hit.tile,1,37))invalid();previous=hit.id;}
      for(const hit of c.damageEvents)if(hit.critical!==undefined&&typeof hit.critical!=="boolean"||hit.healing!==undefined&&typeof hit.healing!=="boolean")invalid();
      for(const hit of c.damageEvents)if(hit.lightRemainingMs!==undefined&&!integer(hit.lightRemainingMs,0,1100))invalid();
    }
    if (!integer(c.last.actor,0,c.capacity) || !integer(c.last.target,0,c.capacity) || !uint(c.last.amount) ||
        !tile(c.last.from) || !tile(c.last.to) || !face(c.last.facing)) invalid();
    if(c.skills!==undefined){
      const k=c.skills,brakk=c.scenario==="brakk-trial-01",expanded=brakk&&(!!dungeon||!!c.brakk?.progression),skillIds=brakk?(expanded?[1,10,11,12,13,14]:[1,10,11]):[1,2,3,4,5];
      if(!k||typeof k.enabled!=="boolean"||typeof k.health!=="boolean"||!(brakk?["none","preview","timing","leap","breach","aim"]:["none","preview","timing","leap"]).includes(k.phase)||
         !integer(k.actor,0,c.capacity)||!integer(k.selected,0,brakk?(expanded?14:11):5)||(k.selected!==0&&!skillIds.includes(k.selected))||!uint(k.starts)||!uint(k.serverNow)||!integer(k.timingFault,0,3)||
         !Array.isArray(k.previewTiles)||k.previewTiles.some(t=>!integer(t,1,37))||!Array.isArray(k.units)||!Array.isArray(k.definitions)||k.definitions.length!==skillIds.length)invalid();
      if(k.enabled&&c.scenario!=="solar-arcanist"&&!brakk)invalid();
      if(k.charging!==undefined&&(typeof k.charging!=="boolean"||!uint(k.chargeStarts)||!integer(k.duration,0,3000)||k.charging&&(k.selected!==12||!["timing","preview"].includes(k.phase))))invalid();
      if(k.sunRay!==undefined&&(!integer(k.sunRay,0,3)||k.sunRay>0&&(k.selected!==12||k.phase!=="timing")))invalid();
      if(k.markTarget!==undefined&&(!integer(k.markTarget,0,c.capacity)||k.markTarget&&!ids.has(k.markTarget)||!integer(k.markReduction,0,30)||Boolean(k.markTarget)!==Boolean(k.markReduction)))invalid();
      if(k.target!==undefined&&!integer(k.target,0,c.capacity)||k.steps!==undefined&&!integer(k.steps,0,expanded?4:k.ranged?3:2)||k.ranged!==undefined&&typeof k.ranged!=="boolean"||k.shotMiss!==undefined&&typeof k.shotMiss!=="boolean")invalid();
      if(k.ranged&&(!brakk||k.selected!==1||!["aim","timing","preview"].includes(k.phase))||k.phase==="aim"&&!k.ranged&&![12,13,14].includes(k.selected))invalid();
      if(k.intent){const i=k.intent;if(!uint(i.sequence)||!integer(i.step,1,5)||!integer(i.skill,0,9)||!text(i.name)||!integer(i.target,0,c.capacity)||!integer(i.tile,0,37)||!integer(i.facing,-1,5)||!uint(i.until))invalid();}
      const skillActors=new Set();
      for(const u of k.units){if(!u||!ids.has(u.actor)||skillActors.has(u.actor)||!uint(u.turn)||!Array.isArray(u.cooldowns)||u.cooldowns.length!==(brakk?(expanded?14:11):9)||u.cooldowns.some(v=>!integer(v,0,255))||(brakk&&(!Array.isArray(u.availability)||u.availability.length!==(expanded?14:11)||u.availability.some(v=>typeof v!=="string"))))invalid();skillActors.add(u.actor);}
      if(k.enabled&&skillActors.size!==ids.size)invalid();
      for(let i=0;i<skillIds.length;++i){const d=k.definitions[i];if(!d||d.id!==skillIds[i]||!text(d.name)||!text(d.description)||d.ap!==1||!integer(d.interval,1,64)||!integer(d.range,0,37)||typeof d.offensive!=="boolean"||(brakk&&typeof d.learned!=="boolean")||d.icon!==undefined&&(typeof d.icon!=="string"||!/^[a-z0-9-]+\.webp$/.test(d.icon))||d.ranged!==undefined&&(typeof d.ranged!=="boolean"||d.ranged&&(!brakk||d.id!==1||d.range!==3)))invalid();}
      for(const d of k.definitions)if([12,13,14].includes(d.id)&&(!integer(d.power,1,30)||!integer(d.criticalPower,1,45)||!integer(d.duration,0,3)))invalid();
      if(brakk&&k.rangeView!=null){const v=k.rangeView;if(!v||!ids.has(v.actor)||!skillIds.includes(v.skill)||!uint(v.until)||!Array.isArray(v.tiles)||!Array.isArray(v.targets)||v.tiles.some(t=>!integer(t,1,37))||new Set(v.tiles).size!==v.tiles.length||v.targets.some(t=>!v.tiles.includes(t))||new Set(v.targets).size!==v.targets.length)invalid();}
      if(brakk){const p=c.brakk,t=c.talents;
        if(!p||typeof p.practice!=="boolean"||![40,100,200].includes(p.raiderHp)||!Array.isArray(p.order)||p.order.length!==6||p.order.filter(Boolean).length!==(expanded&&c.phase!=="setup"?6:3)||new Set(p.order.filter(Boolean)).size!==(expanded&&c.phase!=="setup"?6:3)||p.order.some(id=>id!==0&&!skillIds.includes(id))||!integer(p.level,1,p.progression?65:6)||typeof p.upgraded!=="boolean"||p.progression!==undefined&&typeof p.progression!=="boolean"||typeof p.fullWeightReady!=="boolean"||p.fullWeightReady&&!p.fullWeight)invalid();
        if(t!==undefined){
          if(!t||![1,2,3].includes(t.version)||!integer(t.actor,1,c.capacity)||!integer(t.character,c.phase==="setup"?0:1,4)||t.level!==p.level||!integer(t.points,0,65)||!integer(t.spent,0,64)||!Array.isArray(t.learned)||t.learned.length!==t.spent||new Set(t.learned).size!==t.learned.length||(sandbox&&c.phase!=="setup"?t.free!==true||t.points+t.spent!==t.level-1+(t.earnedBonus||0):t.free===true||t.points+t.spent!==t.level-1+(t.earnedBonus||0))||typeof t.canLearn!=="boolean"||typeof t.testBuild!=="boolean"||t.testBuild===!!p.progression||!Array.isArray(t.branches)||!t.branches.length||t.branches.length>64||!Array.isArray(t.starters)||!Array.isArray(t.nodes)||!t.nodes.length||t.nodes.length>64)invalid();
          if(t.version>=2&&(!integer(t.earnedBonus,0,1)||typeof t.firstChoice!=="boolean"||t.firstChoice&&(!t.earnedBonus||!t.points)))invalid();
          const keys=new Set(["hero"]),nodeIds=new Set(),safeKey=v=>typeof v==="string"&&/^[a-z][a-z0-9-]{0,47}$/.test(v),safeIcon=v=>typeof v==="string"&&/^[a-z0-9-]+\.webp$/.test(v);
          for(const b of t.branches){if(!b||!safeKey(b.key)||keys.has(b.key)||!text(b.name)||!safeIcon(b.icon)||!text(b.description)||!integer(b.radius,1,2000)||!integer(b.angle,-180,180))invalid();keys.add(b.key);}
          const branches=new Set(t.branches.map(b=>b.key));
          for(const n of [...t.starters,...t.nodes]){
            if(!n||!safeKey(n.key)||keys.has(n.key)||!text(n.name)||!text(n.description)||!safeIcon(n.icon)||!branches.has(n.branch)||!safeKey(n.parent)||(n.skill!==undefined&&!integer(n.skill,0,expanded?14:11))||!integer(n.radius,1,2000)||!integer(n.angle,-180,180)||(n.x!==undefined||n.y!==undefined)&&(!integer(n.x,-20000,20000)||!integer(n.y,-20000,20000)))invalid();keys.add(n.key);
          }
          for(const n of t.nodes){
            const ranks=t.version===3?n.rankIds:[n.id];
            if(!integer(n.id,1,64)||n.cost!==1||!integer(n.ranks,1,t.version===3?4:1)||!Array.isArray(ranks)||ranks.length!==n.ranks||ranks[0]!==n.id||new Set(ranks).size!==ranks.length||ranks.some(id=>!integer(id,1,64)||nodeIds.has(id))||!integer(n.skill,0,expanded?14:11)||!Array.isArray(n.requires)||new Set(n.requires).size!==n.requires.length||n.requires.some(id=>!integer(id,1,64)||ranks.includes(id)))invalid();
            for(const id of ranks)nodeIds.add(id);
            if(t.version===3&&(!integer(n.rank,0,n.ranks)||ranks.some((id,i)=>t.learned.includes(id)!==(i<n.rank))))invalid();
          }
          if(t.learned.some(id=>!nodeIds.has(id))||[...t.starters,...t.nodes].some(n=>!keys.has(n.parent))||t.nodes.some(n=>n.requires.some(id=>!nodeIds.has(id)))||t.nodes.some(n=>t.learned.includes(n.id)&&n.requires.some(id=>!t.learned.includes(id))))invalid();
          if(t.version===3&&(t.archetypeLimit!==2||new Set(t.nodes.filter(n=>n.rank>0).map(n=>n.branch)).size>t.archetypeLimit))invalid();
          if(p.breach!==t.learned.includes(1)||p.fullWeight!==t.learned.includes(5))invalid();
          if(t.busy!==undefined&&(typeof t.busy!=="boolean"||!Array.isArray(t.statuses)||t.statuses.some(u=>!ids.has(u.actor)||!integer(u.fracturedBy,0,c.capacity)||typeof u.guard!=="boolean"||!Array.isArray(u.echoTiles)||u.echoTiles.some(v=>!integer(v,1,37)))||!integer(t.effect,0,64)))invalid();
          if(t.echo&&(!ids.has(t.echo.actor)||!uint(t.echo.starts)||!Array.isArray(t.echo.tiles)||t.echo.tiles.some(v=>!integer(v,1,37))))invalid();
        }else if(p.breach!==(!p.progression&&p.level>=2)||p.fullWeight!==(!p.progression&&p.level>=3))invalid();
        if(p.progression){
          const bag=c.inventory;if(!bag||bag.capacity!==10||!uint(bag.gold)||!uint(bag.sequence)||!Array.isArray(bag.slots)||bag.slots.length!==10||bag.slots.some(v=>v!==null&&!integer(v,1,255))||!Array.isArray(c.lootTiles)||c.lootTiles.length>37||new Set(c.lootTiles.map(v=>v.tile)).size!==c.lootTiles.length||c.lootTiles.some(v=>!integer(v.tile,1,37)||!integer(v.gold,0,65535)||v.items===undefined&&!v.gold))invalid();
          if(c.equipment!==undefined){
            const e=c.equipment,h=s.heroes.find(h=>h.id===e?.actor),u=c.units.find(u=>u.id===e?.actor);
            if(!e||![1,2,3].includes(e.version)||!h||e.character!==h.characterId||!u||u.kind!=="hero"||!uint(e.sequence)||typeof e.canChange!=="boolean"||!uint(e.weaponDamage)||!uint(e.armor)||!Array.isArray(e.slots)||e.slots.length!==14||!Array.isArray(e.items)||e.items.length>64||e.canChange&&c.phase==="playing"&&!dungeon?.exploring&&!sandbox?.canEdit)invalid();
            if(e.canChangeWeapons!==undefined&&(typeof e.canChangeWeapons!=="boolean"||e.canChangeWeapons&&!sandbox))invalid();
            const keys=new Set(),items=new Map(),fits=(item,key)=>item.slot===key||["ring-1","ring-2"].includes(item.slot)&&["ring-1","ring-2"].includes(key);
            for(const slot of e.slots){if(!slot||typeof slot.key!=="string"||!/^[a-z][a-z0-9-]{0,31}$/.test(slot.key)||keys.has(slot.key)||!text(slot.name)||slot.item!==null&&!integer(slot.item,1,255))invalid();keys.add(slot.key);}
            for(const item of e.items){
              if(!item||!integer(item.id,1,255)||items.has(item.id)||(item.slot!==null&&!keys.has(item.slot)||item.slot===null&&e.version<2)||!text(item.name)||!text(item.type)||!text(item.description)||typeof item.icon!=="string"||!/^[a-z0-9-]+\.webp$/.test(item.icon)||!integer(item.damage,0,65535)||!integer(item.armor,0,65535))invalid();
              if(e.version>=2&&(!integer(item.ward,0,65535)||!integer(item.value,0,65535)||!["junk","common","uncommon","rare","epic","legendary"].includes(item.rarity)||(item.slot===null)!==(item.rarity==="junk"||e.version===3&&item.heal>0)||item.slot===null&&(item.damage||item.armor||item.ward)))invalid();
              if(e.version===3&&(!integer(item.range,0,3)||!integer(item.heal,0,65535)||typeof item.twoHanded!=="boolean"||item.heal>0&&item.slot!==null||item.twoHanded&&item.slot!=="main-hand"))invalid();
              items.set(item.id,item);
            }
            let damage=0,armor=0,ward=0;
            for(const slot of e.slots)if(slot.item!==null){const item=items.get(slot.item);if(!item||!fits(item,slot.key))invalid();damage+=item.damage;armor+=item.armor;ward+=item.ward||0;}
            let effectiveArmor=armor;
            if(t?.version===3){
              if(e.actor!==t.actor||e.baseArmor!==armor)invalid();
              const ranks=t.nodes.find(n=>n.id===17)?.rank||0;
              effectiveArmor=Math.min(4294967295,Math.floor((armor*(100+5*ranks)+50)/100));
            }
            if(bag.slots.some(id=>id!==null&&!items.has(id))||damage!==e.weaponDamage||effectiveArmor!==e.armor||damage!==u.damage||effectiveArmor!==u.armor)invalid();
            if(dungeon&&e.actor!==dungeon.viewActor)invalid();
            if(e.ward!==undefined&&(!uint(e.ward)||e.ward!==u.ward))invalid();
            if(e.version===3){
              if(typeof e.canDrink!=="boolean"||e.canDrink&&(c.phase!=="playing"||c.active!==e.actor||!c.ap||!u.hp||u.hp===u.maxHp||c.block!=="none"||c.pending||!["none","preview"].includes(k.phase)||k.intent||k.motion)||!Array.isArray(bag.quantities)||bag.quantities.length!==10||bag.quantities.some((q,i)=>bag.slots[i]===null?q!==0:!integer(q,1,items.get(bag.slots[i]).heal?65535:1)))invalid();
              const main=items.get(e.slots.find(s=>s.key==="main-hand")?.item);if(main?.twoHanded&&e.slots.find(s=>s.key==="off-hand")?.item!==null)invalid();
            }
            if(e.version>=2){
              if(e.ward!==ward||!uint(bag.itemSequence)||!integer(bag.lastCount,0,10)||
                 (bag.lastCount===0?bag.lastItem!==null:!items.has(bag.lastItem)))invalid();
              for(const tile of c.lootTiles){
                if(!Array.isArray(tile.items)||tile.items.length>items.size||new Set(tile.items.map(v=>v.id)).size!==tile.items.length||
                   tile.items.some(v=>!items.has(v.id)||!integer(v.count,1,4294967295))||!tile.gold&&!tile.items.length)invalid();
              }
            }
          }else if(bag.slots.some(id=>id!==null))invalid();
          const g=c.progression,m=c.minions,curve=Array.from({length:65},(_,i)=>24*i);
          if(p.practice||p.upgraded||p.raiderHp!==40||!g||g.character!==(dungeon?s.heroes.find(h=>h.id===dungeon.viewActor)?.characterId:sandbox?t.character:1)||!uint(g.xp)||g.level!==p.level||!integer(g.points,0,65)||!integer(g.spent,0,64)||g.points+g.spent!==g.level-1+(g.earnedBonus||0)||t&&(t.points!==g.points||t.spent!==g.spent)||!uint(g.sequence)||!uint(g.lastGain)||g.lastGain>g.xp||g.levelXp!==curve[g.level-1]||g.nextLevelXp!==(g.level<65?curve[g.level]:null)||g.level!==curve.filter(x=>x<=g.xp).length||!dungeon&&!sandbox&&(!m||!["fighting","remove","place","rest","complete","defeat"].includes(m.stage)||!integer(m.defeated,0,3)||m.total!==3||!tile(m.tile)||!face(m.facing)||typeof m.certain!=="boolean"||typeof m.heroPlaced!=="boolean"||m.stage==="place"&&(m.tile===null||m.facing===null)||m.stage==="complete"&&m.defeated!==3))invalid();
        }
        if(k.definitions.find(d=>d.id===11).learned!==p.breach||k.phase==="breach"&&(!p.breach||k.selected!==11))invalid();
      }
      if(k.phase!=="none"&&(!ids.has(k.actor)||!k.selected))invalid();
      if(k.motion&&(!ids.has(k.motion.actor)||!integer(k.motion.tile,1,37)||!integer(k.motion.facing,0,5)||!integer(k.motion.skill,0,brakk?(expanded?14:11):9)||k.motion.talent!==undefined&&!integer(k.motion.talent,0,6)||k.motion.forced!==undefined&&typeof k.motion.forced!=="boolean"))invalid();
      if(k.sunray&&(!ids.has(k.sunray.actor)||!integer(k.sunray.direction,0,5)||!Array.isArray(k.sunray.core)||!Array.isArray(k.sunray.flanks)||[...k.sunray.core,...k.sunray.flanks].some(t=>!integer(t,1,37))))invalid();
    }
  }
  function candidate() {
    if (!state || !state.combat.bindingEnemy) return null;
    const c = state.combat, t = state.tiles.find(t => t.id === api.selectedTile());
    if (!t || !t.fresh || t.status !== "known" || t.patternId === null ||
        (state.session.lobby&&state.session.lobby.active&&t.patternId<=4) ||
        state.session.heroes.some(h => h.patternId === t.patternId) ||
        c.enemies.some(e => e.id !== c.bindingEnemy && e.patternId === t.patternId) ||
        state.tiles.filter(v => v.status === "known" && v.patternId === t.patternId).length !== 1) return null;
    return t;
  }
  function ready() {
    if (!state || state.session.bindingHero || state.combat.bindingEnemy || !state.session.heroCount ||
        !state.combat.enemies.length || state.combat.enemies.some(e => e.presence !== "present") ||
        state.session.heroes.some(h => !h.controller || h.presence !== "present")) return false;
    const all = [...state.session.heroes,...state.combat.enemies], patterns = new Set(all.map(u => u.patternId));
    return patterns.size === all.length && state.tiles.filter(t => t.status === "known").length === all.length &&
      !state.tiles.some(t => t.status === "known" && !patterns.has(t.patternId));
  }

  function canAct() {
    if (!online || busy || window.rpgSession.busy() || !state) return false;
    const c=state.combat,u=c.units.find(u=>u.id===c.active);
    return c.phase==="playing" && !c.dungeon?.busy && state.sandbox?.stage!=="paused" && (!c.dungeon||c.dungeon.viewActor===api.inspectedHero()) && c.block==="none" && !!c.ap && u && u.kind==="hero" &&
      u.controller===state.session.me && api.inspectedHero()===u.id;
  }
  async function action(name, extra={}) {
    if (!online || busy || !state || !state.session.me) throw Error("No current board connection.");
    if ((name==="attack" || name==="end-turn") && !canAct()) throw Error("This hero cannot act now.");
    busy=true;window.dispatchEvent(new CustomEvent("rpg:client",{detail:null}));
    try {
      await api.request("/api/combat/action",{method:"POST",body:new URLSearchParams(Object.assign({
        action:name,boot:state.session.boot,generation:state.session.generation,revision:state.combat.revision},extra))});
      await api.refresh();
    } finally {busy=false;window.dispatchEvent(new CustomEvent("rpg:client",{detail:null}));}
  }
  window.rpgCombat={validateState:validate,candidate,ready,canAct,action,busy:()=>busy};
  window.addEventListener("rpg:state",event=>{
    try {validate(event.detail);state=event.detail;online=true;}
    catch (_) {state=null;online=false;}
  });
  window.addEventListener("rpg:offline",()=>{online=false;});
}());
