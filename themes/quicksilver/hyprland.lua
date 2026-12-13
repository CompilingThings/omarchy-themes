local active_border_color = { colors = { "rgba(e68e0dff)", "rgba(eaeaeaff)" }, angle = 45 }
local inactive_border_color = "rgba(1e1e1ecc)"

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

-- A faint amber glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(e68e0d33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
