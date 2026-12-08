local active_border_color = { colors = { "rgba(f28a3aff)", "rgba(e0466eff)" }, angle = 45 }
local inactive_border_color = "rgba(1e1b20cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint orange glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(f28a3a33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
