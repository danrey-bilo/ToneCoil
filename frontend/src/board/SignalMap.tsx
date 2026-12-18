import type { Routing, RoutingNode, Slot, Translate } from '../api';
import { send } from '../api';
import './signal-map.css';

export function SignalMap({
  map,
  chain,
  selected,
  tr
}: {
  map: Routing;
  chain: Slot[];
  selected: string;
  tr: Translate;
}) {
  const columns = [...new Set(map.nodes.map((n) => n.column))].sort((a, b) => a - b);
  const positions = new Map(columns.map((column, i) => [column, 71 + i * 157]));
  const x = (n: RoutingNode) => positions.get(n.column)!;
  const laneMin = Math.min(0, ...map.nodes.map((n) => n.lane));
  const laneMax = Math.max(0, ...map.nodes.map((n) => n.lane));
  const y = (n: RoutingNode) => 36 + (n.lane - laneMin) * 58;
  const height = 72 + (laneMax - laneMin) * 58;
  const pin = (stereo: boolean, i: number) => (stereo ? (i ? 4 : -4) : 0);
  return (
    <section className="tc-map" aria-label={tr('routing.routingDiagram')}>
      <div
        className="tc-map-scroll"
        tabIndex={0}
        aria-label={tr('routing.scrollRoutingDiagram')}>
        <div className="tc-map-canvas" style={{ width: Math.max(145, columns.length * 157), height }}>
          <svg aria-hidden="true" width="100%" height={height}>
            {map.edges.map((e, i) => {
              const a = map.nodes[e.from],
                b = map.nodes[e.to];
              if (!a || !b) return null;
              const x1 = x(a) + 56,
                x2 = x(b) - 56,
                y1 = y(a) + pin(a.stereoOut, e.outPin),
                y2 = y(b) + pin(b.stereoIn, e.inPin);
              const midpoint = (x1 + x2) / 2;
              return (
                <path
                  key={i}
                  d={`M${x1} ${y1} C${midpoint} ${y1},${midpoint} ${y2},${x2} ${y2}`}
                  fill="none"
                  stroke={e.path === 1 ? '#eabb73' : e.path === 2 ? '#92bdd9' : '#a2cbb7'}
                  strokeWidth={2}
                />
              );
            })}
          </svg>
          {map.nodes.map((n, i) => {
            const slot = chain[n.row];
            const position = { left: x(n), top: y(n) };
            const name = n.nameId ? tr(n.nameId) : n.name;
            if (!slot)
              return (
                <span key={i} className="tc-map-port" style={position}>
                  {name}
                </span>
              );
            return (
              <button
                key={i}
                title={name}
                aria-pressed={slot.instance === selected}
                className="tc-map-node"
                data-off={n.off || n.missing}
                style={position}
                onClick={() => send('inspect', { instance: slot.instance })}>
                {name}
              </button>
            );
          })}
        </div>
      </div>
      {map.edges.some((e) => e.path !== 0) && (
        <div className="tc-map-key">
          <span>{tr('routing.leftChannel')}</span>
          <span>{tr('routing.rightChannel')}</span>
        </div>
      )}
    </section>
  );
}
