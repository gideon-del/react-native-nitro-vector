import { NitroModules } from 'react-native-nitro-modules'
import { type VectorEngine } from './specs/VectorEngine.nitro'
export const vectorEngine =
  NitroModules.createHybridObject<VectorEngine>('VectorEngine')
