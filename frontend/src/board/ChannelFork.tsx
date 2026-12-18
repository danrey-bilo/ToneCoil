import { pathColors, stereoOffset } from './boardLayout';

// Use the same port spacing on the device face, in the library and on drag.
export function ChannelFork({ conversion }: { conversion: 'split' | 'sum' }) {
  return <svg className="channel-fork" aria-hidden="true" viewBox="0 0 88 96" fill="none">
    <g transform={conversion === 'sum' ? 'translate(88 0) scale(-1 1)' : undefined}
      strokeWidth="3" strokeLinecap="round">
      <path d="M0 48 H32" stroke="#70d7bf"/>
      {[0, 1].map(port => {
        const y = 48 + (port ? stereoOffset : -stereoOffset);
        return <g key={port} stroke={pathColors[port]}>
          <path d={`M32 48 C48 48 48 ${y} 65 ${y} H88`}/>
          <circle cx="72" cy={y} r="4" fill="#121619" strokeWidth="2"/>
        </g>;
      })}
      <circle cx="30" cy="48" r="7" stroke="#10161a" fill="#d5e0dc"/>
      <circle cx="30" cy="48" r="3" fill="#364448"/>
    </g>
  </svg>;
}
