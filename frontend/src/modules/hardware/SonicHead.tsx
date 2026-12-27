import { memo } from 'react';
import { Housing } from './Housing';
import type { Box } from './design';

// The old photo contains silver upper guards and the first inch of a
// different grille. Use only its tolex lip and side rails.
// The two end returns are cut from clean sections of the same top roll.
export const SonicHead=memo(function SonicHead({prefix,art,crop,fail}:{
  prefix:string;art:string;crop:Box;fail():void;
}){
  const u=(name:string)=>'url(#'+prefix+name+')';
  const base='#'+prefix+'hood';
  const deck='M10 236V109Q10 93 23 84L70 45Q79 39 96 39H1158Q1175 39 1184 45L1231 84Q1244 93 1244 109V236H1203V124H51V236Z';
  return <>
    <defs>
      <image id={prefix+'hood'} href={art} width="1254" height="310" onError={fail}/>
      <path id={prefix+'rail'} d="M90 44Q92 41.3 97 41.3H121Q126 41.3 123 44L93 75Q90 76.9 87 76.9H63Q59 76.9 62 74Z"/>
      <clipPath id={prefix+'body'}><path d={deck}/></clipPath>
      <linearGradient id={prefix+'feather'} x1="0" x2="1" y1="0" y2="0">
        <stop offset=".58" stopColor="#fff"/><stop offset="1" stopColor="#fff" stopOpacity="0"/>
      </linearGradient>
      <mask id={prefix+'blend'} maskUnits="userSpaceOnUse" x="0" y="0" width="160" height="140">
        <rect width="149" height="140" fill={u('feather')}/>
      </mask>
      <linearGradient id={prefix+'roll'} x1="0" x2="1" y1="0" y2=".01">
        <stop stopColor="#0d0e0e" stopOpacity=".88"/><stop offset=".14" stopColor="#0d0e0e" stopOpacity=".44"/>
        <stop offset=".48" stopColor="#121312" stopOpacity=".15"/><stop offset="1" stopColor="#141716" stopOpacity="0"/>
      </linearGradient>
      <linearGradient id={prefix+'steel'} x1=".21" y1="0" x2=".79" y2="1">
        <stop stopColor="#848584"/><stop offset=".19" stopColor="#fcfaf1"/>
        <stop offset=".265" stopColor="#dfdfde"/><stop offset=".43" stopColor="#c8c8c4"/>
        <stop offset=".71" stopColor="#e6e2d9"/><stop offset=".84" stopColor="#fdfcf4"/>
        <stop offset="1" stopColor="#aaa8a1"/>
      </linearGradient>
      <linearGradient id={prefix+'seam'} x1="0" y1="0" x2="0" y2="1">
        <stop stopColor="#0b0909" stopOpacity="0"/><stop offset=".53" stopColor="#09090b" stopOpacity=".25"/>
        <stop offset=".71" stopColor="#0b0b0d" stopOpacity=".5"/><stop offset="1" stopColor="#0b0b0d" stopOpacity="0"/>
      </linearGradient>
    </defs>
    <g data-layer="enclosure" clipPath={u('body')}>
      <Housing id={prefix+'areas'} slug="super-sonic" crop={crop}>
        {/* One sheet for the side rails and one for the entire uninterrupted lip.
            No separately interpolated seam runs across the front of the case. */}
        <svg x="0" y="115" width="1254" height="122" viewBox="0 151 1254 122"
          preserveAspectRatio="none" overflow="hidden"><use href={base}/></svg>
        {/* In this projection the front of the foot falls at y=72.45.
            Leave the last quarter of the lid clear in front of it. Sample
            the uninterrupted roll separately from the flat leatherette. */}
        <svg x="0" y="84.5" width="1254" height="40.5" viewBox="0 83.3 1254 51.7"
          preserveAspectRatio="none" overflow="hidden">
          <use href={base}/>
          {[0,1].map(side=><g key={side} transform={side?'translate(1254 0) scale(-1 1)':undefined}>
            <g mask={u('blend')}>
              <svg width="150" height="135" viewBox={side?'897 0 150 135':'172 0 150 135'} overflow="hidden">
                <use href={base}/>
              </svg>
            </g>
            <rect x="10" y="77" width="55" height="60" fill={u('roll')}/>
          </g>)}
        </svg>
        <svg x="0" y="37" width="1254" height="48.35" viewBox="0 56 1254 27.5"
          preserveAspectRatio="none" overflow="hidden">
          <use href={base}/>
          <g transform="translate(1254 0) scale(-1 1)">
            <svg x="357" width="270.5" height="88" viewBox="125 0 229 88" preserveAspectRatio="none" overflow="hidden">
              <use href={base}/>
            </svg>
            <svg x="627" width="270" height="88" viewBox="897 0 232 88" preserveAspectRatio="none" overflow="hidden">
              <use href={base}/>
            </svg>
          </g>
          {[0,1].map(side=><g key={side} transform={side?'translate(1254 0) scale(-1 1)':undefined}>
            <g mask={u('blend')}>
              <svg width="150" height="100" viewBox={side?'897 0 150 100':'172 0 150 100'} overflow="hidden">
                <use href={base}/>
              </svg>
            </g>
            <rect x="10" y="56" width="72" height="28" fill={u('roll')} opacity=".69"/>
          </g>)}
        </svg>
        <rect x="46" y="106" width="1162" height="28" fill={u('seam')}/>
        {[0,1].map(side=><g key={side} transform={side?'translate(1254 0) scale(-1 1)':undefined}>
          <clipPath id={prefix+'turn'+side}><path d="M7 91L15 96Q16 105 29 110Q46 117 51 122V151H7Z"/></clipPath>
          <g clipPath={u('turn'+side)}>
            <svg y="84" width="52" height="67" viewBox="0 120 52 67" overflow="hidden">
              <use href={base} y="-35"/>
            </svg>
          </g>
        </g>)}
      </Housing>
    </g>
    {/* All passes share the same camera. Never reflect a glint or slide a
        bracket independently of the slotted end and its contact patch. */}
    <image data-layer="handle-shadow" x="427" y="13.45" width="400" height="68"
      href="/factory/hardware/stock/sonic-contact.webp" onError={fail}/>
    <image data-layer="handle" x="427" y="13.45" width="400" height="68"
      href="/factory/hardware/stock/sonic-strap.webp" onError={fail}/>
    {([['buckle','/factory/hardware/stock/sonic-buckle.webp'],
       ['handle-screws','/factory/hardware/stock/sonic-heads.webp']] as const).map(([layer,file])=>
      <g key={layer} data-layer={layer}>
        {[0,200].map(offset=><svg key={offset} x={427+offset} y="13.45" width="200" height="68"
          viewBox={offset+' 0 200 68'} overflow="hidden">
          <image width="400" height="68" href={file} onError={fail}/>
        </svg>)}
      </g>)}
    <g data-layer="chassis-straps">
      {[0,1].map(side=><g key={side} transform={side?'translate(1254 0) scale(-1 1)':undefined}>
        <g fill="#0c0b09" stroke="#0a0909" strokeLinejoin="round"
          transform={side?'translate(-.48 .9)':'translate(.48 .9)'}>
          <use href={'#'+prefix+'rail'} strokeWidth="5" opacity=".077"/>
          <use href={'#'+prefix+'rail'} strokeWidth="3" opacity=".145"/>
          <use href={'#'+prefix+'rail'} strokeWidth="1.1" opacity=".36"/>
        </g>
        <use href={'#'+prefix+'rail'} transform="translate(0 .74)" fill="#5c5b59"/>
        <use href={'#'+prefix+'rail'} fill={u('steel')} stroke="#e1dfd3" strokeWidth=".64"/>
        <path d="M90 44H119L91 75H62Z" fill={u('brush')} opacity=".23"/>
        <path d="M64 74L93 43M91 74L121 43" stroke="#fff" opacity=".57" strokeWidth=".9"/>
        {[ [106.5,46],[77.5,71.8] ].map(([x,y],i)=><g key={x} transform={'translate('+x+' '+y+') skewX(-40) scale(1 .42)'}>
          <ellipse rx="6.4" ry="5.6" fill={u('edge')}/>
          <svg x="-10" y="-10" width="20" height="20" viewBox={side+' '+i+' 1 1'} overflow="hidden">
            <image href="/factory/hardware/parts/phillips.webp" width="2" height="2"/>
          </svg>
        </g>)}
      </g>)}
    </g>
  </>;
});
