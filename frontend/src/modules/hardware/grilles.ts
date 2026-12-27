// Pitch is the physical tile width per 1000 of cabinet width. The perceived
// brightness through a woven grille depends on the gaps as well as the yarn.
export type Grille={
  weave:string; pitch:number; cover:number; back:string; fold?:number;
  nameplate?:'white' | 'script' | 'chrome'; metallic?:boolean;
};
export const grilles:Record<string,Grille>={
  'jazz-combo':{weave:'jazz',    pitch:266,cover:.90,back:'#141415',nameplate:'white'}
};
