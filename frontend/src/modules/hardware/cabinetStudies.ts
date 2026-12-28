import studies from './cabinetStudies.json';

// Only local, unsigned studies use these landmarks. They are expressed in
// the same 1000-unit coordinates as the released baffles and microphone rigs.
type Rect = [number, number, number, number];
type Placement = {
  id:string; ratio:number; cloth:Rect; badges:Rect[]; drivers:[number,number,number][];
  speaker:string; voice:string; inches:number; opacity:number;
  edge:number; foreshortening?:number[]; baffleBacking?:Rect; recallProfileMic?:boolean;
  stand:{width:number; left:number; right:number; side:number; foot:number; axial:boolean;
    sweep:number; bore:number; guide:number; flag:boolean};
};

export const cabinetStudies = studies as unknown as Record<string,Placement>;
export const isCabinetStudy = (slug?:string) => !!slug && Object.prototype.hasOwnProperty.call(cabinetStudies,slug);
