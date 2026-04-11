import { type HybridObject } from 'react-native-nitro-modules'

export interface Vec2JS {
  x: number
  y: number
}

export interface RectJS {
  width: number
  height: number
  x: number
  y: number
}

export interface Path extends HybridObject<{
  android: 'c++'
  ios: 'c++'
}> {
  moveTo(point: Vec2JS): void
  lineTo(point: Vec2JS): void

  curveTo(cp1: Vec2JS, cp2: Vec2JS, cp3: Vec2JS): void
  // pointAt(t: number): Vec2JS
  // tangentAt(t: number): Vec2JS
  // normalAt(t: number): Vec2JS

  // offset(distance: number): Path
  // unite(otherPath: Path): Path
  // subtract(otherPath: Path): Path
  // intersect(otherPath: Path): Path

  close(): void
  getBounds(): RectJS
  pointCount(): number
  getLength(): number
  getArea(): number
  // curvatureAt(t: number): number
  // flatten(): Vec2JS[]
  toSvgString(): string
}

export interface VectorEngine extends HybridObject<{
  android: 'c++'
  ios: 'c++'
}> {
  createPath(): Path
  parseSvgPath(d: string): Path
}
