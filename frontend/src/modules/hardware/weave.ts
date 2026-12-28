// The cloth is prefiltered at export. Between two calibrated screen
// widths, interpolate in premultiplied light so neither the grille's
// transparency nor the underlying cones change with the sample count.
export function neighborSample(centers: readonly number[], source: number, pixels: number) {
  const center=centers[source];
  if(center===undefined) return;
  const index=pixels<center?source-1:source+1;
  const neighbor=centers[index];
  if(neighbor===undefined) return;
  const weight=Math.min(1,(pixels-center)/(neighbor-center));
  return weight>0 ? {index,weight} : undefined;
}
