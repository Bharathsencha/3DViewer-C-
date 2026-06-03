import os
import re

dark_to_light = {
    '#0f172a': '#f8fafc',
    '#1e293b': '#ffffff',
    '#334155': '#e2e8f0',
    '#4a5568': '#cbd5e1',
    '#f1f5f9': '#0f172a',
    '#94a3b8': '#475569',
    '#64748b': '#64748b', # Keep roughly same for mid-tones
    '#cbd5e1': '#334155',
    '#60a5fa': '#2563eb'
}

light_to_dark = {v: k for k, v in dark_to_light.items()}
# Resolve conflicts if any

print("Hack is feasible, we will write it in C++.")
