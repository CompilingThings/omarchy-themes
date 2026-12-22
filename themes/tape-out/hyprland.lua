local active_border_color = { colors = { "rgba(d08a55ff)", "rgba(6fc6ecff)" }, angle = 45 }
local inactive_border_color = "rgba(1a1c1ecc)"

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

-- A faint glow round the focused window, like a wire that carries a signal
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(3fa9d633)",
      color_inactive = "rgba(00000000)",
    },
  },
})
