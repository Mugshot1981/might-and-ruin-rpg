(function (root, factory) {
  "use strict";
  const api = factory();
  if (typeof module === "object" && module.exports) module.exports = api;
  else root.rpgRoom = api;
})(typeof window !== "undefined" ? window : this, function () {
  "use strict";
  const radius = 35, height = Math.sqrt(3) * radius / 2;
  const dx = [0, 1, 1, 0, -1, -1], dy = [-2, -1, 1, 2, 1, -1];
  const key = (x, y) => `${x},${y}`;
  const valid = cell => cell && Number.isInteger(cell.x) && Number.isInteger(cell.y) &&
    Math.abs(cell.x) <= 64 && Math.abs(cell.y) <= 64 && (cell.x - cell.y) % 2 === 0;
  function center(cell) { return {x: cell.x * 1.5 * radius, y: cell.y * height}; }
  function vertices(cell, scale = 1) {
    const c = center(cell);
    return Array.from({length: 6}, (_, i) => ({x: c.x + Math.cos(i * Math.PI / 3) * radius * scale,
      y: c.y + Math.sin(i * Math.PI / 3) * radius * scale}));
  }
  function edge(cell, direction) {
    const v = vertices(cell), i = (direction + 4) % 6;
    return [v[i], v[(i + 1) % 6]];
  }
  const points = values => values.map(v => `${v.x.toFixed(3)},${v.y.toFixed(3)}`).join(" ");
  function create(room) {
    if (!room || typeof room.id !== "string" || !room.id || typeof room.name !== "string" || !room.name ||
        !Array.isArray(room.floor) || !room.floor.length || room.floor.length > 512 ||
        !Array.isArray(room.doors) || room.doors.length > 128) throw Error("Onvolledige kamergegevens.");
    const floor = new Set();
    for (const cell of room.floor) {
      if (!valid(cell) || floor.has(key(cell.x, cell.y))) throw Error("Ongeldige vloerhex.");
      floor.add(key(cell.x, cell.y));
    }
    const doors = new Set();
    for (const door of room.doors) {
      if (!valid(door) || !Number.isInteger(door.facing) || door.facing < 0 || door.facing > 5 ||
          !floor.has(key(door.x, door.y)) || (door.exit!==undefined&&typeof door.exit!=="boolean") || (door.exit===true?floor.has(key(door.x + dx[door.facing], door.y + dy[door.facing])):!floor.has(key(door.x + dx[door.facing], door.y + dy[door.facing]))))
        throw Error("Ongeldige deuropening.");
      const signature = [key(door.x, door.y), key(door.x + dx[door.facing], door.y + dy[door.facing])].sort().join("/");
      if (doors.has(signature)) throw Error("Dubbele deuropening.");
      doors.add(signature);
    }
    const boundary = [];
    for (const cell of room.floor) for (let d = 0; d < 6; d++)
      if (!floor.has(key(cell.x + dx[d], cell.y + dy[d]))) boundary.push(edge(cell, d));
    return {room, boundary, contains: cell => !!cell && floor.has(key(cell.x, cell.y))};
  }
  function draw(parent, model, tiles, document) {
    const ns = "http://www.w3.org/2000/svg";
    const node = (name, attrs) => {
      const n = document.createElementNS(ns, name);
      for (const [k, v] of Object.entries(attrs)) n.setAttribute(k, String(v));
      return n;
    };
    const physical = new Set(tiles.map(t => key(t.x, t.y)));
    const floor = node("g", {class: "room-floor"}), walls = node("g", {class: "room-walls"});
    for (const cell of model.room.floor) floor.append(node("polygon", {
      points: points(vertices(cell)), fill: "url(#floor-stone)",
      class: physical.has(key(cell.x, cell.y)) ? "floor-cell" : "floor-cell continuation"
    }));
    const d = model.boundary.map(([a, b]) => `M${a.x},${a.y}L${b.x},${b.y}`).join(" ");
    for (const [className, width] of [["wall-shadow", 24], ["wall-face", 15], ["wall-highlight", 1.4]])
      walls.append(node("path", {d, class: className, "stroke-width": width, fill: "none"}));
    const openings = node("g", {class: "room-openings"});
    for (const door of model.room.doors) {
      const [a, b] = edge(door, door.facing), c = {x: (a.x + b.x) / 2, y: (a.y + b.y) / 2};
      const g = node("g", {transform: `translate(${c.x},${c.y}) rotate(${door.facing * 60})`});
      g.append(node("path", {d: "M-12,0H12", class: "door-threshold"}));
      g.append(node("path", {d: "M-17,-5v10M17,-5v10", class: "door-posts"}));
      openings.append(g);
    }
    parent.replaceChildren(floor, walls, openings);
  }
  return {radius, height, dx, dy, center, vertices, edge, points, create, draw};
});
