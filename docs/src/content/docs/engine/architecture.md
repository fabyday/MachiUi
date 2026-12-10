---
title: Architecture
description: Main MachiUI engine modules and how they work together.
sidebar:
  order: 1
---

MachiUI is split into native engine services, renderer backends, platform hosts, and the JavaScript runtime layer.

## Core

`Source/Core` contains the service model, scene graph, element primitives, view management, timers, and shared engine types. This layer owns the runtime state that renderers and scripts operate on.

## Elements

`Source/Elements` contains built-in UI element implementations. Text elements also provide layout measurement so the layout engine can reserve the correct space before rendering.

## Layout

MachiUI uses its C++ layout engine for Flexbox, Block, Grid, Stack, and Dock layout. JavaScript props and class names are resolved into element attributes, then the native scene graph computes layout before rendering.

A layout pass borrows the existing element tree. Each element stores its style and a border box relative to its parent. The engine dispatches to a shared, stateless `ILayout` implementation. Measurement reads the tree and uses a pass-local cache. Arrangement writes bounds to that tree. A caller may schedule independent roots concurrently with separate contexts. Finish arranging a root before rendering, hit testing, or mutating its descendants.

The default display is column flex. Use `display: block` for vertical flow, `grid` with a positive `gridColumns` count for equal-width columns and content-sized rows, or `stack` to overlay children. In a `dock` container, each child's `dock` value selects an edge or fills the remaining space in document order. All five support `position: absolute` with offsets relative to the parent's content box. These are native layout primitives with a subset of CSS properties.

## Renderer

`Source/Renderer` contains render queues and backend interfaces. On Windows, the DirectX 12 backend draws solid UI rectangles and uses DirectWrite/Direct2D interop for text. On macOS, the Metal backend draws solid rectangles and basic bitmap text into a `CAMetalLayer`. See the [Metal backend guide](../metal-backend/) for its supported features and limitations.

## Platform

`Source/MinimalPlatform` contains operating-system hosts. The macOS host creates AppKit windows and processes application events, but does not yet forward input into the engine. The Windows host owns native windows and forwards pointer, keyboard, resize, focus, and close events into the engine.

## Scripting

`Source/Scripting` embeds QuickJS and exposes `MachiNative` bindings. The React reconciler calls those bindings to create elements, update props, attach event handlers, and query layout geometry.

## JavaScript Runtime

`Source/Javascript` contains the React reconciler, DOM compatibility shim, style utilities, and React DOM compatibility entry points. UI code can use React patterns while still targeting the native scene graph.
